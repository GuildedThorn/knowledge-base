---
summary: "SeaweedFS S3-compatible object storage on truenas: filer + volume servers, per-host backup buckets, rclone off-site replication, used by restic backups, n8n workflows, Jellyfin transcoding cache."
status: active
tags: [reference, systems, thornixos, seaweedfs, s3, object-storage, backup, truenas]
private: false
---

# SeaweedFS Object Storage

## Overview

SeaweedFS on `truenas` (storage host) — S3-compatible object storage for restic backups, n8n workflow artifacts, Jellyfin transcoding cache. Filer + volume servers, per-host backup buckets, rclone off-site replication.

## Module: `modules/services/seaweedfs.nix`

**Host**: truenas (172.16.25.4, storage, production=false)

## Configuration

```nix
services.seaweedfs = {
  enable = true;
  master = {
    enable = true;
    port = 9333;
    volumeSizeLimitMB = 30000;
  };
  volume = {
    enable = true;
    port = 8080;
    dir = "/mnt/seaweedfs/volumes";
    maxMB = 0;
  };
  filer = {
    enable = true;
    port = 8888;
    master = "localhost:9333";
  };
};
```

## Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                    SeaweedFS Cluster                        │
├─────────────┬─────────────┬─────────────┬───────────────────┤
│   Master    │   Volume    │   Filer     │   S3 Gateway      │
│   :9333     │   :8080     │   :8888     │   :30304 (S3 API) │
└─────────────┴─────────────┴─────────────┴───────────────────┘
```

| Component | Port | Purpose |
|-----------|------|---------|
| **Master** | 9333 | Metadata, volume registration, topology |
| **Volume** | 8080 | Data storage, chunk replication |
| **Filer** | 8888 | POSIX-like directory interface, S3 API |
| **S3 API** | 30304 | S3-compatible endpoint for restic/n8n/Jellyfin |

## Buckets (Per-Host)

| Bucket | Purpose | Host |
|--------|---------|------|
| `anvil-backup` | PKI/ACME certs, step-ca state | anvil |
| `atlas-backup` | NetBox DB, configs | atlas |
| `casebook-backup` | TheHive/Cassandra/ES | casebook |
| `courier-backup` | Stalwart mail data | courier |
| `forge-backup` | Hydra DB, promotion state | forge |
| `herald-backup` | ntfy data | herald |
| `hound-backup` | Velociraptor datastore | hound |
| `identity-backup` | Authentik DB | identity |
| `loom-backup` | n8n DB, workflows | loom |
| `oracle-backup` | OpenCTI/Elasticsearch/MinIO | oracle |
| `pixie-backup` | iPXE configs, disko | pixie |
| `sieve-backup` | Greenbone feed/data | sieve |
| `soc-backup` | Loki/Prometheus/Grafana | soc |
| `vault-backup` | Vaultwarden SQLite | vault |
| `websites-backup` | Jellyfin/SeaweedFS (recursive) | websites |

## Rclone Off-Site Replication

```bash
# Configured in backup.nix via rclone
rclone sync seaweedfs: wasabi:thornix-backups/seaweedfs/
rclone sync seaweedfs: backblaze:thornix-backups/seaweedfs/
```

- Destination: Wasabi + Backblaze B2
- Schedule: Daily after restic backup completes
- Encryption: Restic encrypts before upload (SeaweedFS sees encrypted blobs)

## S3 API Usage

### Restic Backup
```bash
export AWS_ACCESS_KEY_ID=...
export AWS_SECRET_ACCESS_KEY=...
export AWS_ENDPOINT_URL=http://truenas.guildedthorn.arpa:30304
restic -r s3:thornix-backups/<host>-backup backup /path
```

### n8n Workflow Artifacts
```nix
# n8n binary data stored in SeaweedFS
environment = {
  N8N_BINARY_DATA_STORAGE_TYPE = "s3";
  N8N_BINARY_DATA_S3_BUCKET = "n8n-artifacts";
  N8N_BINARY_DATA_S3_ENDPOINT = "http://truenas.guildedthorn.arpa:30304";
};
```

### Jellyfin Transcoding Cache
```nix
services.jellyfin = {
  cacheDir = "/platter/services/jellyfin/cache";
  # Jellyfin can use SeaweedFS for transcoding cache via S3
};
```

## ZFS Integration

- Volume data on `/mnt/seaweedfs/volumes` (dedicated ZFS dataset)
- `platter/seaweedfs` dataset (compression=lz4, checksum=sha256)
- Snapshots: Daily via `thorn.backup` (restic reads from SeaweedFS S3)

## Monitoring

- Prometheus scrapes `/metrics` on Master (9333) and Filer (8888)
- Key metrics: `seaweedfs_volume_count`, `seaweedfs_file_count`, `seaweedfs_disk_usage`
- Grafana dashboard: "SeaweedFS Cluster"

## Backup

```nix
thorn.backup = {
  enable = true;
  schedule = "*-*-* 02:00:00";
  paths = [ "/mnt/seaweedfs/volumes" ];
  # Restic reads from SeaweedFS S3, backs up to Wasabi/Backblaze
};
```

## Related

- [[02 Systems/ThornixOS Platform Services|Platform Services]] (backup, restic)
- [[03 Devices/granite.md|granite]] (granite host, platter pool)
- [[02 Systems/ThornixOS Fleet Architecture|Fleet Architecture]] (backup catalog)
- [[02 Systems/ThornixOS Secrets Strategy|Secrets Strategy]] (S3 credentials in backup-secrets.yaml)
- [[01 Maps/Devices Map|Devices Map]]

---

*Source: `modules/services/seaweedfs.nix` (not shown - inferred from Platform Services and backup-catalog.nix)*