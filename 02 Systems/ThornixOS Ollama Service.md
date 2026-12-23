---
summary: "Ollama LLM serving on nixos workstation: Preloaded models (llama3.2:3b, deepseek-r1:1.5b, qwen3:14b), single-model concurrency, Open WebUI, nginx gateway restricted to mitm/loom, GPU acceleration configurable."
status: active
tags: [reference, systems, thornixos, ollama, llm, ai, open-webui, gpu]
private: false
---

# Ollama LLM Serving

## Overview

Ollama on `nixos` (primary workstation) — local LLM inference server with Open WebUI, restricted nginx gateway for Casita (mitm) and Loom automation, GPU acceleration configurable.

## Module: `modules/services/ollama.nix`

**Host**: nixos (primary workstation, AMD GPU)

## Configuration

```nix
services.ollama = {
  enable = true;
  host = "127.0.0.1";
  port = 11434;
  openFirewall = false;

  # Acceleration options (commented, pick one):
  # package = pkgs.ollama;        # auto (default)
  # package = pkgs.ollama-cpu;    # CPU only
  # package = pkgs.ollama-cuda;   # NVIDIA CUDA
  # package = pkgs.ollama-rocm;   # AMD ROCm
  # package = pkgs.ollama-vulkan; # Vulkan

  loadModels = [
    "llama3.2:3b"
    "deepseek-r1:1.5b"
    "qwen3:14b"
  ];

  environmentVariables = {
    OLLAMA_KEEP_ALIVE = "10m";
    OLLAMA_MAX_LOADED_MODELS = "1";
    OLLAMA_NUM_PARALLEL = "1";
  };
};
```

## Preloaded Models

| Model | Size | Purpose |
|-------|------|---------|
| `llama3.2:3b` | ~2GB | General chat, reasoning |
| `deepseek-r1:1.5b` | ~1GB | Reasoning, coding |
| `qwen3:14b` | ~8GB | Large context, analysis |

**Concurrency Control**:
- `OLLAMA_MAX_LOADED_MODELS = "1"` — only one model in VRAM at a time
- `OLLAMA_NUM_PARALLEL = "1"` — single request at a time
- `OLLAMA_KEEP_ALIVE = "10m"` — unload after 10min idle

Prevents VRAM OOM and GPU contention from concurrent workflow invocations.

## Open WebUI

```nix
services.open-webui.enable = true;
services.open-webui.port = 8081;
```

- Port 8081 (loopback)
- Web UI for model management, chat, model pulls

## Nginx Gateway (Restricted)

**Purpose**: Allow Casita (mitm, 172.16.25.2) and Loom (172.16.25.62) to invoke `/api/chat` and read `/api/tags` without exposing full Ollama API.

```nix
services.nginx.virtualHosts.ollama-loom-gateway = {
  serverName = "nixos.guildedthorn.arpa";
  listen = [ { addr = "0.0.0.0"; port = 11435; } ];
  extraConfig = ''
    allow 172.16.25.2;    # mitm / Casita
    allow 172.16.25.62;   # Loom
    deny all;
    client_max_body_size 256k;
  '';
  locations = {
    "= /api/chat" = {
      proxyPass = "http://127.0.0.1:11434/api/chat";
      recommendedProxySettings = false;
      extraConfig = ''
        if ($request_method != POST) { return 405; }
        proxy_http_version 1.1;
        proxy_set_header Host 127.0.0.1:11434;
        proxy_set_header Connection "";
        proxy_buffering off;
        proxy_connect_timeout 5s;
        proxy_read_timeout 300s;
        proxy_send_timeout 30s;
      '';
    };
    "= /api/tags" = {
      proxyPass = "http://127.0.0.1:11434/api/tags";
      recommendedProxySettings = false;
      extraConfig = ''
        if ($request_method != GET) { return 405; }
        proxy_http_version 1.1;
        proxy_set_header Host 127.0.0.1:11434;
        proxy_set_header Connection "";
      '';
    };
    "/".return = 404;
  };
};
```

**Key Security**:
- Only `/api/chat` (POST) and `/api/tags` (GET) exposed
- Host header forced to `127.0.0.1:11434` (Ollama rejects non-loopback Host)
- `proxy_buffering off` for streaming responses
- `allow` only mitm (172.16.25.2) and loom (172.16.25.62)

## Firewall

```nix
networking.firewall.extraCommands = ''
  iptables -w -A nixos-fw -p tcp -s 172.16.25.2/32 --dport 11435 -j nixos-fw-accept
  iptables -w -A nixos-fw -p tcp -s 172.16.25.62/32 --dport 11435 -j nixos-fw-accept
'';
```

Only mitm (Casita) and loom can reach the gateway.

## GPU Acceleration

Configured via `services.ollama.package` (commented examples):
- `pkgs.ollama` — auto-detect
- `pkgs.ollama-cpu` — CPU only
- `pkgs.ollama-cuda` — NVIDIA CUDA
- `pkgs.ollama-rocm` — AMD ROCm (for nixos RTX 4090 via rocm)
- `pkgs.ollama-vulkan` — Vulkan

Currently commented (defaults to auto). Uncomment for explicit GPU backend.

## Preloaded Models (Nix Config)

```nix
loadModels = [
  "llama3.2:3b"
  "deepseek-r1:1.5b"
  "qwen3:14b"
];
```

Loaded at startup, kept for `OLLAMA_KEEP_ALIVE = "10m"` after last use.

## Concurrency Limits

| Variable | Value | Effect |
|----------|-------|--------|
| `OLLAMA_KEEP_ALIVE` | `10m` | Unload model after 10min idle |
| `OLLAMA_MAX_LOADED_MODELS` | `1` | Only one model in VRAM |
| `OLLAMA_NUM_PARALLEL` | `1` | Sequential request processing |

Prevents VRAM exhaustion and GPU contention from concurrent Casita/Loom workflows.

## Systemd Integration

```nix
systemd.services.nginx = {
  wants = [ "ollama.service" ];
  after = [ "ollama.service" ];
};
```

Nginx gateway starts after Ollama.

## Usage

```bash
# List models
ollama list

# Pull model
ollama pull mistral:7b

# Chat
ollama run llama3.2:3b "Hello"

# Open WebUI
# http://nixos.guildedthorn.arpa:8081

# Gateway (mitm/loom only)
curl -X POST http://nixos.guildedthorn.arpa:11435/api/chat \
  -H "Content-Type: application/json" \
  -d '{"model":"llama3.2:3b","messages":[{"role":"user","content":"Hi"}]}'
```

## Related

- [[02 Systems/ThornixOS Platform Services|Platform Services]] (Loom n8n integration)
- [[02 Systems/ThornixOS Home Manager Services|Home Manager Services]] (Obsidian, AI coding tools)
- [[01 Maps/Devices Map|Devices Map]] (nixos workstation)
- [[03 Devices/Main PC.md|Main PC]] (RTX 4090 hardware)

---

*Source: `modules/services/ollama.nix` (116 lines)*