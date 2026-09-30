---
summary: "Linux operating-system concepts, systemd, containers, Nix language, NixOS modules, flakes, and reproducibility notes."
status: active
tags: [reference, engineering, linux, nix, systems, index]
private: false
---

# Linux, Nix, and Systems - Index

## Purpose

Linux operating-system concepts, systemd, containers, Nix language, NixOS modules, flakes, and reproducibility notes.

## Notes

- [[06 Reference/engineering/linux-nix-systems/containers-namespaces-and-cgroups|Containers, Namespaces, and cgroups]] - Linux containers package processes with namespace isolation and cgroup resource control rather than full machine virtualization.
- [[06 Reference/engineering/linux-nix-systems/cpu-cache-branch-prediction-and-numa|CPU Cache, Branch Prediction, and NUMA]] - CPU performance depends heavily on cache locality, branch predictability, memory ordering, vectorization, and NUMA placement.
- [[06 Reference/engineering/linux-nix-systems/ebpf-programs-maps-and-verifier|eBPF Programs, Maps, and Verifier]] - eBPF runs verified programs at kernel hook points using maps, helpers, program types, and verifier-enforced safety constraints.
- [[06 Reference/engineering/linux-nix-systems/flakes-lockfiles-and-inputs|Flakes, Lockfiles, and Inputs]] - Nix flakes package inputs, outputs, and lockfiles into a reproducible interface for packages, apps, dev shells, and NixOS systems.
- [[06 Reference/engineering/linux-nix-systems/home-manager-and-user-environments|Home Manager and User Environments]] - Home Manager manages user-level packages, dotfiles, services, and application config with Nix modules.
- [[06 Reference/engineering/linux-nix-systems/io-uring-linux-async-io|io_uring Linux Async I/O]] - io_uring is Linux's shared-ring asynchronous I/O interface for submitting operations and receiving completions with fewer syscall transitions.
- [[06 Reference/engineering/linux-nix-systems/kubernetes-pod-security-standards|Kubernetes Pod Security Standards]] - Kubernetes Pod Security Standards define Privileged, Baseline, and Restricted profiles for controlling pod-level privilege and isolation.
- [[06 Reference/engineering/linux-nix-systems/linux-debugging-strace-perf-bpf|Linux Debugging with strace, perf, and eBPF]] - Linux production debugging often starts with syscalls, scheduler/CPU profiles, kernel events, and dynamic tracing.
- [[06 Reference/engineering/linux-nix-systems/linux-filesystems-vfs-and-permissions|Linux Filesystems, VFS, and Permissions]] - Linux filesystems expose persistent and virtual resources through VFS objects, permissions, ownership, mounts, and special file types.
- [[06 Reference/engineering/linux-nix-systems/linux-memory-management|Linux Memory Management]] - Linux memory management combines virtual memory, page tables, demand paging, reclaim, swapping, NUMA, huge pages, and cgroup limits.
- [[06 Reference/engineering/linux-nix-systems/linux-processes-signals-and-exec|Linux Processes, Signals, and exec]] - Linux process control centers on fork/clone, exec, wait, signals, file descriptors, and exit status.
- [[06 Reference/engineering/linux-nix-systems/linux-scheduler-cgroups-and-priority|Linux Scheduler, cgroups, and Priority]] - Linux scheduling uses policies, priorities, CPU affinity, cgroups, and pressure signals to allocate CPU under contention.
- [[06 Reference/engineering/linux-nix-systems/nix-language-and-derivations|Nix Language and Derivations]] - The Nix language builds lazy attribute-set expressions that evaluate to derivations, which describe reproducible build actions.
- [[06 Reference/engineering/linux-nix-systems/nixos-modules-options-and-evaluation|NixOS Modules, Options, and Evaluation]] - NixOS modules merge option declarations and definitions into a system configuration evaluated into activation and service artifacts.
- [[06 Reference/engineering/linux-nix-systems/reproducible-builds-and-binary-caches|Reproducible Builds and Binary Caches]] - Reproducible builds and binary caches let teams verify, share, and deploy build outputs with stronger supply-chain confidence.
- [[06 Reference/engineering/linux-nix-systems/systemd-timers-journald-and-observability|systemd Timers, journald, and Service Observability]] - systemd timers schedule units, while journald captures structured logs and service metadata for local operational visibility.
- [[06 Reference/engineering/linux-nix-systems/systemd-units-targets-and-dependencies|systemd Units, Targets, and Dependencies]] - systemd models services, mounts, sockets, timers, devices, and boot milestones as units with explicit dependencies and ordering.

## Related

- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[06 Reference/engineering/engineering-source-corpus|Engineering Source Corpus]]
- [[01 Maps/Reference Map]]
