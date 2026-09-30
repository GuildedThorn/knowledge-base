---
summary: "TheHive (Casebook) incident response on casebook host: Docker Compose (Cassandra 4.1, Elasticsearch 8.19, TheHive 5.7.3), SHA256-pinned, admin bootstrap replacing default password, health checks every 5min, ACME cert, IP-restricted nginx, backup with quiesce and integrity check."
status: active
tags: [reference, systems, thornixos, thehive, casebook, incident-response, cassandra, elasticsearch, docker-compose, backup]
private: false
---

# TheHive (Casebook) Incident Response

## Overview

Casebook (TheHive) on `casebook` host (172.16.25.59, incident-response role) — Docker Compose stack: Cassandra 4.1, Elasticsearch 8.19, TheHive 5.7.3. All images pinned to SHA256. Admin bootstrap replaces default password. Health checks every 5min. IP-restricted nginx. Backup with quiesce and SQLite integrity check.

## Module: `modules/services/thehive.nix`

**Host**: casebook (172.16.25.59, incident-response, production)

## Docker Compose Stack (`casebook-compose.yaml`)

| Service | Image | Memory | Purpose |
|---------|-------|--------|---------|
| `cassandra` | `cassandra:4.1.11` (SHA256) | 4GB | TheHive backend (CQL) |
| `elasticsearch` | `elasticsearch:8.19.15` (SHA256) | 4GB | Search, indexing |
| `thehive` | `strangebee/thehive:5.7.3` (SHA256) | 4GB | Incident response platform |

All pinned to SHA256 digests. Bridge network `casebook`.

### Cassandra

- Cluster: `TheHive`, PasswordAuthenticator
- `MAX_HEAP_SIZE=3G`, `HEAP_NEWSIZE=512M`
- Auth: `cassandra`/`cassandra`
- Health: `cqlsh -u cassandra -p cassandra -e 'describe keyspaces'`

### Elasticsearch

- Single node, security enabled
- `ELASTIC_PASSWORD` from secrets
- `ES_JAVA_OPTS=-Xms3G -Xmx3G`
- `thread_pool.search.queue_size=100000`
- `bootstrap.memory_lock=true`

### TheHive

- Image: `strangebee/thehive:5.7.3` (SHA256)
- Command: `--no-config --no-config-secret` (config via mounted files)
- Java: `-Xms3000M -Xmx3000M -XX:MaxMetaspaceSize=400m`
- Port: 127.0.0.1:9000
- Depends on: cassandra (healthy), elasticsearch (healthy)

## Configuration Files (Generated)

### `application.conf` (mounted at `/etc/thehive/application.conf`)

```hocon
include "/etc/thehive/secret.conf"

db.janusgraph.storage {
  backend = cql
  hostname = ["cassandra"]
  cql {
    cluster-name = thp
    keyspace = thehive
    username = "cassandra"
    password = "cassandra"
  }
}

include "/etc/thehive/index.conf"

storage {
  provider = localfs
  localfs.location = /opt/thp/thehive/files
}

application.baseUrl = "https://casebook.guildedthorn.arpa"
play.http.context = "/"
stream.longPolling.refresh = 45 seconds
```

### `index.conf` (mounted at `/etc/thehive/index.conf`)

```hocon
db.janusgraph.index.search {
  backend = elasticsearch
  hostname = ["elasticsearch"]
  index-name = thehive
  elasticsearch.http.auth {
    type = "basic"
    basic {
      username = "elastic"
      password = "$ELASTICSEARCH_PASSWORD"
    }
  }
}
```

### `secret.conf` (mounted at `/etc/thehive/secret.conf`)

```hocon
play.http.secret.key="<THEHIVE_APP_SECRET>"
```

### `logback.xml`

Structured JSON logging, STDOUT appender, kamonTraceId for tracing.

## Secret Generation (`prepare` oneshot)

Generates on first boot:
- `ELASTICSEARCH_PASSWORD` (32-byte hex)
- `THEHIVE_APP_SECRET` (32-byte hex)

Written to `/var/lib/casebook/secrets.env` (mode 0600).

## Admin Bootstrap (`casebook-thehive-admin` oneshot)

Replaces default `admin@thehive.local` / `secret` credentials:

1. Tries `secret` (default)
2. If fails, tries generated password from `.admin-password.pending`
3. On success: changes password to generated one
4. Writes final password to `/var/lib/casebook/admin-initial-password`
5. Creates `securedMarker` and `runtimeSecuredMarker` files
6. Nginx returns 503 until marker exists

## Health Checks

- **Compose check** (build-time): `docker-compose config --quiet`
- **Health service** (`casebook-thehive-health`): Every 5min
  - All 3 containers running
  - HTTPS `https://casebook.guildedthorn.arpa/` returns 200
  - Requires `runtimeSecuredMarker` (admin bootstrapped)
- **Timer**: OnBootSec=5m, OnUnitActiveSec=5m

## Backup

```nix
thorn.backup = {
  enable = true;
  schedule = "*-*-* 05:00:00";
  paths = [ "/var/lib/casebook" "/var/lib/docker/volumes" ];
  quiesceServices = [ "casebook-thehive.service" ];
  cleanupCommand = ''systemctl start casebook-thehive-health.service'';
  restorePaths = [ "/var/lib/casebook/secrets.env" ];
};
```

- Quiesces TheHive service during backup
- Restore validates by starting health check

## Nginx + ACME

- Hostname: `casebook.guildedthorn.arpa`
- ACME cert (own domain)
- Nginx reverse proxy: `proxyPass = "http://127.0.0.1:9000"`
- Allowed networks: 127.0.0.1, ::1, 172.16.25.0/24, 192.168.1.0/24, 10.10.10.0/24
- Returns 503 until `runtimeSecuredMarker` exists
- `client_max_body_size 1g` (file uploads)
- `proxy_read_timeout 600s`

## Kernel Tuning

```nix
boot.kernel.sysctl."vm.max_map_count" = 1048575;  # for Elasticsearch
```

## Docker

```nix
virtualisation.docker = {
  enable = true;
  enableOnBoot = true;
  daemon.settings = {
    "live-restore" = true;
    "log-driver" = "journald";
    "userland-proxy" = false;
  };
};
```

## Admin Commands

| Command | Purpose |
|---------|---------|
| `casebook-admin-password` | Show initial admin password (root) |
| `casebook-compose` | docker-compose wrapper (root) |

## Compose Stack (`casebook-compose.yaml`)

```yaml
version: '3.8'
services:
  cassandra:
    image: cassandra:4.1.11@sha256:95cfb41915d562c208332e387575a9edb72f77ce7f62bd3e594b00ab4121f90d
    # ... Cassandra config
  elasticsearch:
    image: elasticsearch:8.19.15@sha256:f0133ed868820f60fb71131147b4a9c2a7f9ed1bf197737b478e117509134ab8
    # ... Elasticsearch config
  thehive:
    image: strangebee/thehive:5.7.3@sha256:4cf586b727633e663ab036bd7ca85a5853909fb0896ac7dd51fdde0206458939
    # ... TheHive config
```

All images pinned to SHA256. Bridge network `casebook`.

## Related

- [[11 Security/playbook/pentest-playbook-index|Pentest Playbook]] (IR playbooks)
- [[11 Security/tools/tools-index|Tools Index]] (TheHive usage)
- [[02 Systems/ThornixOS Fleet Architecture|Fleet Architecture]] (casebook role)
- [[02 Systems/ThornixOS Platform Services|Platform Services]]
- [[01 Maps/Network Map|Network Map]]
- [[02 Systems/ThornixOS Secrets Strategy|Secrets Strategy]]

---

*Source: `modules/services/thehive.nix` (490 lines) + `modules/services/casebook-compose.yaml` (98 lines)*