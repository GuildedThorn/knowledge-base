---
summary: Keep short command references that are useful enough to reuse but not large enough to deserve their own notes.
status: active
tags: [reference]
---

## Purpose

Keep short command references that are useful enough to reuse but not large enough to deserve their own notes. General, accurate commands only — anything host-specific belongs in the host's own note.

## NixOS

```bash
# Rebuild the current host from the flake and switch
sudo nixos-rebuild switch --flake .#<host>

# Build without switching (dry activation / test)
sudo nixos-rebuild test --flake .#<host>
sudo nixos-rebuild build --flake .#<host>

# Build a config for a remote host and deploy it over SSH
nixos-rebuild switch --flake .#<host> --target-host root@<host> --use-remote-sudo

# Update flake inputs (nixpkgs, home-manager, ...)
nix flake update            # all inputs
nix flake lock --update-input nixpkgs

# Inspect / garbage collect the store
nix-store --gc
sudo nix-collect-garbage -d          # also delete old generations
nix profile history

# Roll back the last activation
sudo nixos-rebuild switch --rollback

# Search for a package
nix search nixpkgs <term>

# Enter a throwaway shell with a package
nix shell nixpkgs#<pkg>
```

See [[02 Systems/NixOS - Rebuild and Host Selection|Rebuild and Host Selection]].

## Git

```bash
git status -sb                       # compact status + branch
git log --oneline --graph --decorate --all
git switch -c <branch>               # create + switch
git restore --staged <file>          # unstage
git restore <file>                   # discard working change
git commit --amend --no-edit         # fold into last commit
git rebase --onto <new> <old> <br>   # replant a branch
git stash push -m "wip"; git stash pop
git reflog                           # recover "lost" commits
git remote -v
```

## systemd / journal

```bash
systemctl status <unit>
systemctl restart <unit>
systemctl --user status <unit>       # user services
journalctl -u <unit> -f              # follow
journalctl -b -p err                 # this boot, errors+
journalctl --since "1 hour ago"
systemd-analyze blame                # boot time by unit
```

## SSH / networking

```bash
ssh -J jump@bastion user@internal    # ProxyJump through a bastion
ssh -L 8080:localhost:80 host        # local port forward
ssh -R 9000:localhost:9000 host      # remote port forward
ssh-copy-id user@host
ss -tulpn                            # listening sockets
ip -br a                             # brief interface addresses
ip route
mtr <host>                           # traceroute + ping combined
```

See [[05 Network/SSH Access|SSH Access]] and [[05 Network/Remote Recovery|Remote Recovery]].

## WireGuard

```bash
sudo wg show                         # peers, handshakes, transfer
sudo wg-quick up wg0
sudo wg-quick down wg0
wg genkey | tee priv | wg pubkey > pub
```

See [[05 Network/WireGuard - Road Warrior|WireGuard - Road Warrior]].

## ZFS / `granite` (platter pool)

```bash
zpool status -v
zpool list
zfs list -o name,used,avail,mountpoint
zfs list -t snapshot
zpool scrub <pool>
zfs get compressratio <dataset>
```

See [[03 Devices/granite|granite]].

## RTL-SDR / radio

```bash
rtl_test -t                          # confirm dongle + tuner
rtl_fm -f 162.55M -M fm -s 22050 | play -r 22050 -t raw -e s -b 16 -c 1 -
SoapySDRUtil --find                  # enumerate SDR devices
```

See [[10 Hobbies/Amateur Radio and SDR|Amateur Radio and SDR]].

## Related

- [[01 Maps/Software Map|Software Map]]
- [[01 Maps/NixOS Map|NixOS Map]]
- [[01 Maps/Network Map|Network Map]]
- [[01 Maps/Reference Map]]
