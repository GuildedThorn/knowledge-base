---
summary: "Zeek network sensor on firewall/mitm: passive monitoring, JSON logs, Community ID for Suricata correlation, TLS trust anchor for private CA, topology exporter to Prometheus, Alloy to Loki with GeoIP."
status: active
tags: [reference, systems, thornixos, zeek, network-security, nsm, prometheus, loki, alloy]
private: false
---

# Zeek Network Sensor

## Overview

Zeek on `firewall` (perimeter) and `mitm` (lab) — passive network sensor, JSON logs, Community ID for Suricata correlation, optional TLS trust anchor for private CA cert validation, topology exporter to Prometheus, Alloy ships logs to Loki with GeoIP enrichment.

## Module: `modules/services/zeek.nix`

**Hosts**: firewall (profile=soc), mitm (profile=lab)

## Profiles

| Profile | Purpose | Notice Policies |
|---------|---------|-----------------|
| **soc** | Production LAN protection | SSH bruteforce, TLS cert validation, expiring certs, heartbleed |
| **lab** | Isolated detonation segment | Only protocol analyzers (DNS, conn, HTTP, TLS/SNI/JA3/JA4) |

## Configuration Options

```nix
options.thorn.zeek = {
  enable = lib.mkEnableOption "a passive Zeek network sensor";

  profile = lib.mkOption {
    type = lib.types.enum [ "soc" "lab" ];
    default = "soc";
    description = "Which notice layer to load. 'soc' = production; 'lab' = detonation segment.";
  };

  interface = lib.mkOption {
    type = lib.types.str;
    default = "vmbr0";
    description = "Interface or bridge Zeek captures in promiscuous mode.";
  };

  localNetworks = lib.mkOption {
    type = lib.types.listOf lib.types.str;
    default = [ "172.16.25.0/24" ];
    description = "Networks Zeek classifies as local/protected.";
  };

  tlsTrustAnchor = lib.mkOption {
    type = lib.types.nullOr lib.types.path;
    default = null;
    description = "Optional PEM root cert added to Zeek's TLS trust table for private CA cert validation.";
  };

  captureFilter = lib.mkOption {
    type = lib.types.nullOr lib.types.str;
    default = null;
    example = "not (host 172.16.25.3 and host 172.16.25.51 and tcp port 3100)";
    description = "Optional libpcap filter to exclude Alloy→Loki flow (prevents ingestion loop).";
  };

  topology = { ... };  # bounded live topology export
};
```

## Zeek Policy (Generated)

### Raw Policy (Always Loaded)

```zeek
@load policy/tuning/json-logs           # JSON output
@load base/protocols/ssl                # TLS analyzer (SNI, JA3/JA4)
@load policy/misc/stats                 # 5-min heartbeat + packet/drop/process counters
@load policy/misc/capture-loss          # Capture loss detection

# SOC-only notice policies:
@load policy/protocols/ssh/detect-bruteforcing
@load policy/protocols/ssl/expiring-certs
@load policy/protocols/ssl/heartbleed
@load policy/protocols/ssl/known-certs
@load policy/protocols/ssl/validate-certs

redef SSH::password_guesses_limit = 30;
redef SSH::guessing_timeout = 30mins;
redef SSL::notify_certs_expiration = LOCAL_HOSTS;
redef SSL::notify_when_cert_expiring_in = 30days;
redef Notice::type_suppression_intervals += { [SSL::Invalid_Server_Cert] = 1day };

@load policy/protocols/conn/community-id-logging
@load policy/frameworks/notice/community-id
@load policy/protocols/conn/mac-logging
@load policy/protocols/conn/known-hosts
@load policy/protocols/conn/known-services

# Zeek 7 treats all RFC1918 as local unless told otherwise
redef Site::private_address_space_is_local = F;
redef Site::local_nets = { 172.16.25.0/24 };

# Log rotation
redef Log::default_rotation_interval = 24hrs;
redef Log::default_rotation_dir = "rotated";
redef LogAscii::enable_leftover_log_rotation = T;

# No CaptureLoss::Too_Little_Traffic on quiet periods
redef CaptureLoss::minimum_acks = 0;
```

### TLS Trust Anchor (Optional)

```zeek
redef SSL::root_certs += {
  ["CN=ThornCloud_CA,O=GuildedThorn"] = "\x30\x82\x01\x...";  # DER-encoded cert
};
```

Generated from PEM via `openssl x509 -outform DER | od -An -v -tx1`.

## Zeek Arguments

```nix
zeekArgs = [
  "-i" cfg.interface           # capture interface
  "-C"                         # ignore checksum errors (virtio/bridge)
  "-W"                         # internal watchdog
  "-U" "/run/zeek/status"      # status file
] ++ optional captureFilter [ "-f" cfg.captureFilter ] ++ [ checkedPolicy ];
```

- `-C` ignores checksum errors (virtio/bridge traffic)
- `-W` enables watchdog + status file at `/run/zeek/status`
- Capture filter excludes Alloy→Loki flow (prevents ingestion loop)

## Topology Exporter (Python)

```nix
topologyExporter = pkgs.writeTextFile {
  name = "thorn-zeek-topology-exporter";
  destination = "/bin/thorn-zeek-topology-exporter";
  executable = true;
  text = '''#!${pkgs.python3} ... ${builtins.readFile ./zeek-topology-exporter.py}''';
};
```

**Purpose**: Builds bounded live topology graph from `conn.log` → Prometheus textfile.

**Config**:
```nix
topology = {
  enable = true;
  windowSeconds = 300;      # rolling window
  bucketSeconds = 10;       # aggregation bucket
  renderIntervalSeconds = 5; # Prometheus textfile refresh
  maxNodes = 128;           # bounded cardinality
  maxEdges = 256;
  knownHosts = { ... };     # stable labels for known IPs
};
```

**Metrics**: `thorn_topology_edge_connections`, `thorn_topology_edge_bytes`, `thorn_topology_edge_packets`, `thorn_topology_node_bytes`, plus exporter health metrics.

## Systemd Services

### Zeek

```nix
systemd.services.zeek = {
  User = "zeek"; Group = "zeek";
  UMask = "0027";
  WorkingDirectory = "/var/log/zeek";
  LogsDirectory = "zeek"; LogsDirectoryMode = "0750";
  StateDirectory = "zeek"; StateDirectoryMode = "0750";
  RuntimeDirectory = "zeek"; RuntimeDirectoryMode = "0750";
  AmbientCapabilities = [ "CAP_NET_ADMIN" "CAP_NET_RAW" ];
  CapabilityBoundingSet = [ "CAP_NET_ADMIN" "CAP_NET_RAW" ];
  NoNewPrivileges = true;
  CPUQuota = "200%"; MemoryMax = "4G"; Nice = 10;
  IOSchedulingClass = "idle";
  ProtectSystem = "strict"; ProtectHome = true; PrivateTmp = true;
  ProtectKernelTunables = true; ProtectKernelModules = true;
  ProtectControlGroups = true; RestrictRealtime = true;
  LockPersonality = true; SystemCallArchitectures = "native";
  RestrictAddressFamilies = [ "AF_UNIX" "AF_PACKET" "AF_INET" "AF_INET6" "AF_NETLINK" ];
};
```

### Topology Exporter

```nix
User = "zeek-topology"; Group = "zeek-topology";
SupplementaryGroups = [ "zeek" ];
RuntimeDirectory = "thorn-topology"; RuntimeDirectoryMode = "0755";
IPAddressDeny = "any"; PrivateNetwork = true;
MemoryMax = "256M"; CPUQuota = "25%"; TasksMax = 32;
```

## Alloy Integration

```nix
systemd.services.alloy.serviceConfig.SupplementaryGroups = [ "zeek" ];

environment.etc."alloy/zeek.alloy".text = ''
  local.file_match "zeek" {
    path_targets = [{ "__path__" = "/var/log/zeek/*.log", job="zeek", host="${hostName}", sensor="${cfg.interface}" }];
  }
  loki.source.file "zeek" { targets = local.file_match.zeek.targets; forward_to = [loki.relabel.zeek.receiver]; }

  loki.relabel "zeek" {
    forward_to = [loki.process.zeek.receiver];
    rule { source_labels=["filename"]; regex=".*/([^.]+)\\.log"; replacement="$1"; target_label="zeek_log"; }

    loki.process "zeek" {
      stage.json { expressions = { event_ts = "ts" }; drop_malformed = true; }
      stage.timestamp { source="event_ts"; format="Unix"; action_on_failure="skip"; }

      # Only notice.log = security findings
      stage.match {
        selector = "{job=\"zeek\", zeek_log=\"notice\"} |~ \"\\\"src\\\":\\\"[^\\\"]+\\\"\"";
        pipeline_name = "geoip_notice_source";
        stage.json { expressions = { geoip_src_ip = "src" }; }
        stage.geoip { source="geoip_src_ip"; db="/etc/GeoIP/DBIP-City-Lite.mmdb"; db_type="city"; }
        stage.geoip { source="geoip_src_ip"; db="/etc/GeoIP/DBIP-ASN-Lite.mmdb"; db_type="asn"; }
        stage.static_labels { values = { geoip_enriched = "true" }; }
        stage.structured_metadata { values = { geoip_src_ip="", geoip_city_name="", ... }; }
      }
      forward_to = [loki.write.soc.receiver];
    };
  };
'';
```

**Key**: Only `notice.log` enriched with GeoIP (City + ASN). Conn/DNS/HTTP/TLS telemetry not enriched.

## Log Rotation

```nix
redef Log::default_rotation_interval = 24hrs;
redef Log::default_rotation_dir = "rotated";
redef LogAscii::enable_leftover_log_rotation = T;
systemd.tmpfiles.rules = [ "d /var/log/zeek/rotated 0750 zeek zeek 7d" ];
```

- Daily rotation, 7-day retention in `rotated/`
- Current files never age-cleaned while open

## Capture Filter

```nix
captureFilter = "not (host 172.16.25.3 and host 172.16.25.51 and tcp port 3100)";
```

Excludes Alloy→Loki flow (SOC IP + Loki port) to prevent ingestion loop.

## TLS Trust Anchor

```nix
tlsTrustAnchor = /path/to/ThornCloud_CA.crt;  # optional
```

Adds private CA to Zeek's native `SSL::root_certs` table for passive cert validation.

## Community ID

```zeek
@load policy/protocols/conn/community-id-logging
@load policy/frameworks/notice/community-id
```

Enables correlation with Suricata (same flow ID).

## Capture Loss

```zeek
@load policy/misc/capture-loss
redef CaptureLoss::minimum_acks = 0;  # no false alerts on quiet periods
```

## Stats Heartbeat

```zeek
@load policy/misc/stats
```

5-minute heartbeat + packet/drop/process counters — SOC liveness check.

## Related

- [[02 Systems/ThornixOS Security Services|Security Services]] (zeek module)
- [[02 Systems/ThornixOS Security Services|Suricata IDS]] (correlation via Community ID)
- [[02 Systems/ThornixOS Platform Services|Platform Services]] (Alloy, Loki, Prometheus)
- [[02 Systems/ThornixOS GeoIP Service|GeoIP Service]] (MMDB databases)
- [[02 Systems/ThornixOS Hardware Profiles|Hardware Profiles]] (firewall/mitm hardware)
- [[01 Maps/Network Map|Network Map]]
- [[01 Maps/Security Map|Security Map]]
- [[02 Systems/ThornixOS Hardware Profiles|Firewall hardware]]

---

*Source: `modules/services/zeek.nix` (616 lines) + `modules/services/zeek-topology-exporter.py` (596 lines)*