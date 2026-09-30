---
summary: "Suricata IDS on websites/mitm: af-packet capture, EVE JSON to Loki via Alloy, NIC offload disabling, live ruleset reload, GeoIP enrichment, ET Open + abuse.ch rules, disabled rules for noise."
status: active
tags: [reference, systems, thornixos, suricata, ids, network-security, loki, alloy, geoip]
private: false
---

# Suricata IDS

## Overview

Suricata IDS on `websites` (perimeter) and `mitm` (lab) — af-packet capture, EVE JSON to Loki via Alloy, live ruleset reload, NIC offload disabling, GeoIP enrichment, ET Open + abuse.ch rules with noise reduction.

## Module: `modules/services/suricata.nix`

**Hosts**: websites (perimeter), mitm (lab)

## Configuration Options

```nix
options.thorn.suricata.interfaces = lib.mkOption {
  type = lib.types.listOf lib.types.str;
  default = [ "eth0" ];
  description = 'Interfaces Suricata captures on via af-packet. Include "lo" on hosts whose real ingress is a tunnel terminating on loopback (e.g. cloudflared).';
};

options.thorn.suricata.bpfFilter = lib.mkOption {
  type = lib.types.nullOr lib.types.str;
  default = null;
  example = "ip or ip6 or arp";
  description = 'Optional BPF capture filter applied to every af-packet interface. Scopes the sensor to the traffic it exists to inspect.'
};
```

**Host Configurations**:
- **websites**: `interfaces = [ "enp42s0" ]` (perimeter NIC)
- **mitm**: `interfaces = [ "enp9s0" ]` (lab NIC), `bpfFilter = "ip or ip6 or arp"`

## Suricata Configuration

```nix
services.suricata = {
  enable = true;
  settings = {
    vars.address-groups.HOME_NET = "[172.16.25.0/24,127.0.0.0/8]";
    af-packet = map (interface: { inherit interface; } // optional bpf-filter) cfg.interfaces;
    stream.checksum-validation = "no";
    default-packet-size = 65549;  # for loopback MTU 64KB
    outputs = [
      { eve-log = {
          enabled = true; filetype = "regular"; filename = "eve.json";
          community-id = true;
          types = [ { alert.tagged-packets = "yes"; } { anomaly.enabled = "yes"; } { ssh = { }; } ];
        };
      }
    ];
  };
  enabledSources = [
    "et/open"
    "abuse.ch/sslbl-blacklist"
    "abuse.ch/sslbl-c2"
    "oisf/trafficid"
  ];
  disabledRules = [
    "2200121"  # SURICATA Ethertype unknown (STP/LLDP)
    "re:modbus"
    "re:dnp3"
    "2047122"  # Cloudflare tunnel (host IS a tunnel)
    "2035173"  # Codeberg (flake input)
  ];
};
```

## Key Settings

| Setting | Value | Purpose |
|---------|-------|---------|
| `vars.address-groups.HOME_NET` | `[172.16.25.0/24, 127.0.0.0/8]` | Protected networks |
| `af-packet` | Per-interface capture | Zero-copy kernel capture |
| `stream.checksum-validation` | `no` | Loopback/virtual NICs have invalid checksums |
| `default-packet-size` | `65549` | Loopback MTU 64KB, avoid truncation |
| `outputs.eve-log` | JSON, `eve.json` | Community ID, alerts, anomalies, SSH |

## Rule Sources

| Source | Purpose |
|--------|---------|
| `et/open` | Emerging Threats Open (community rules) |
| `abuse.ch/sslbl-blacklist` | SSL blocklist |
| `abuse.ch/sslbl-c2` | C2 SSL certs |
| `oisf/trafficid` | Traffic identification |

## Disabled Rules (Noise Reduction)

| Rule | Reason |
|------|--------|
| `2200121` | SURICATA Ethertype unknown — STP/LLDP from switches, ~99% of alerts |
| `re:modbus` | Industrial protocols irrelevant on web host |
| `re:dnp3` | Industrial protocols, Suricata 8.0.3 can't enable dnp3 |
| `2047122` | Cloudflare tunnel detection — host IS a legitimate tunnel |
| `2035173` | Codeberg.org DNS — flake pulls from Codeberg |

## Live Ruleset Reload

```nix
systemd.services.suricata-update.serviceConfig.ExecStartPost =
  "-+/run/current-system/sw/bin/systemctl kill --signal=SIGUSR2 suricata.service";
```

- `suricata-update` timer rewrites rules daily
- `SIGUSR2` triggers live ruleset reload (no restart)
- `+` runs outside DynamicUser sandbox, `-` tolerates service not running

## NIC Offload Disabling

```nix
systemd.services.suricata-nic-offload = {
  before = [ "suricata.service" ];
  after = [ "network.target" ];
  script = ''
    ethtool -K ${interface} gro off gso off tso off lro off || true
  '';
};
```

**Disabled offloads**: GRO, GSO, TSO, LRO (cause super-frames, distort reassembly)
**Skipped**: `lo` (loopback packets genuinely 64KB)

## GeoIP Enrichment

```nix
thorn.geoip.enable = true;  # installs /etc/GeoIP/DBIP-City-Lite.mmdb + ASN
```

Alloy pipeline enriches alerts:
```yaml
stage.geoip { source = "geoip_src_ip"; db = "/etc/GeoIP/DBIP-City-Lite.mmdb"; db_type = "city"; }
stage.geoip { source = "geoip_src_ip"; db = "/etc/GeoIP/DBIP-ASN-Lite.mmdb"; db_type = "asn"; }
stage.static_labels { values = { geoip_enriched = "true" } }
```

Enrichment only on `event_type="alert"` (not all flow records).

## Alloy Integration

```nix
systemd.services.alloy.serviceConfig.SupplementaryGroups = [ "suricata" ];
```

Alloy reads `/var/log/suricata/eve.json` (group `suricata`), ships to Loki.

## Systemd Hardening

```nix
systemd.services.suricata.serviceConfig.ProtectProc = lib.mkForce "invisible";
systemd.services.suricata.serviceConfig.TimeoutStartSec = "5min";
```

- `ProtectProc=invisible` (fixes upstream `ProtectProc=true` invalid)
- 5min timeout for rule validation at startup

## Host Configurations

| Host | Interfaces | BPF Filter | Role |
|------|------------|------------|------|
| `websites` | `[ "enp42s0" ]` | (none) | Perimeter web host |
| `mitm` | `[ "enp9s0" ]` | `ip or ip6 or arp` | Lab sensor |

## Related

- [[02 Systems/ThornixOS Security Services|Security Services]] (suricata module)
- [[02 Systems/ThornixOS Platform Services|Platform Services]] (Alloy, Loki)
- [[02 Systems/ThornixOS Security Services|Observability]] (Loki, Grafana)
- [[02 Systems/ThornixOS GeoIP Service|GeoIP Service]] (MMDB databases)
- [[01 Maps/Security Map|Security Map]]
- [[01 Maps/Network Map|Network Map]]

---

*Source: `modules/services/suricata.nix` (239 lines)*