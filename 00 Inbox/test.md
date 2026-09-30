```
### 3. Network Data Has Three Sources of Truth

The same IP address appears in:

- `hosts/inventory.nix` 
- `hosts/<name>/networking.nix`
- `hosts/<name>/proxmox.nix`

Make `hosts/inventory.nix` authoritative for:

- Hostname
- Address
- Platform
-= Class
- Deployment status

Add a common static-LAN module that derives:

- `networking.hostName`
- Address
- Gateway
- Prefix
- Nameservers

Host-specific networking files should retain only firewall and routing exceptions.

### 4. SSH Policy and Keys Are Unnecessarily Host-Specific

Eighteen host key files only import `hosts/identity/admin-ssh-keys.nix`, while corresponding computer modules import those shims again.

Refactor this by:

- Moving fleet keys to `hosts/shared/admin-ssh-keys.nix`
- Letting the QEMU/server profile configure root recovery access
- Extending `modules/services/ssh.nix:1-18` to own the complete SSH baseline
- Removing repeated SSH overrides from computer modules
\
### 5. Telemetry Staging Logic Is Duplicated

Telemetry staging logic is copied across ten computer modules, including:
\
- `modules/computers/casebook.nix:3-5`
- `modules/computers/forge.nix:6-7`
- `modules/computers/vault.nix:4-5`

The common server profile should:

- Derive `${hostName}/telemetry.nix`
- Import it when present
\- Select the canary module from inventory metadata

### 6. Disk Layouts Are Mostly Parameterized Copies

`hosts/atlas/disko.nix` and `hosts/casebook/disko.nix` differ primarily in swap size.

Add a small `lib/mk-qemu-disk.nix` function accepting:

- `device`
- `swapSize`

Keep small host-specific files that call this function instead of constructing the complete disk schema repeatedly.

### 7. Proxmox Profiles Repeat Derivable Fields

Files such as the following repeat data that can be derived:

- `hosts/atlas/proxmox.nix:1-10`
- `hosts/casebook/proxmox.nix:1-14`

Repeated fields include:

- Inventory address
- Administrator keys
- Predictable ISO label
- Predictable disk serial

Update `modules/services/proxmox-provisioner.nix:17-110` to derive defaults from:
'\'
- Host name
- VMID
- Inventory
- Shared administrator keys

Host profiles should contain only:

- VMID
- Resource configuration
- Readiness checks
- Genuine overrides

### 8. Global External Module Imports Increase Evaluation Scope

`modules/core/base.nix:5-17` imports ten upstream modules into every configuration.

Move specialized imports to their consumers:

| External module | Consumer                    |
| --------------- | --------------------------- |
| Hyprland        | `desktop-hyprland`          |
| Proxmox         | `services-proxmox`          |
| Lanzaboote      | Secure-boot host or profile |
| Disko           | Disk-managed profiles       |
| Flatpak         | Desktop configurations      |

The following inputs currently appear only in `flake.nix` and the global import list:

- `nix-flatpak`
- `sc0710`
- `scroll-flake`

If no module options intentionally rely on their defaults, remove these inputs after evaluation verification.

### 9. Home Manager Guest Profiles Are Identical

These files are exact duplicates:

- `hosts/proxmox-guest/home.nix`
- `hosts/vmware-guest/home.nix`

Create a shared XFCE guest Home Manager profile. Keep host-specific files only when they contain actual overrides.

### 10. Inventory and Service Catalog Overlap

`hosts/inventory.nix` and `hosts/service-catalog.nix` both store:

- Roles
- FQDNs
- Addresses
- Many identical probe URLs

Define clear ownership:

- Inventory contains machines and their deployment/monitoring enrollment.
- Service catalog contains services, launch URLs, icons, and aliases.
- Service probes are generated from the service catalog.
- Inventory retains only machine-level probes.

Add constructors to `service-catalog.nix` so managed entries:

- Derive `host = inventoryHost`
- Validate that referenced inventory hosts exist

### 11. The Current Baseline Enables Costly Services Everywhere

`modules/services/observability.nix:30-66` enables node-exporter and firewall rules even when `thorn.telemetry.enable` is false.

`modules/services/audit.nix:44-130` and the vendored audit stack are also enabled unconditionally through `thorn-core`.

If this is intentional security policy, make it explicit:

- **Headless production profile:** full audit and node exporter
- **Interactive profile:** session-scoped audit
- **Templates and validation VMs:** opt in or use a lighter validation profile

### 12. Validation Covers Nix but Not Repository Scripts

`modules/core/quality-checks.nix` currently runs:

- Nixfmt
- Statix
- Deadnix

Add flake checks for:

- Python unit tests using:
  ```sh
  python -m unittest discover -p '*_test.py'
  ```
- ShellCheck for the six shell scripts
- JSON parsing for dashboards and workflows
- YAML parsing or Compose validation where practical
- Fleet invariants:
  - Unique service IDs
  - Valid inventory references
  - Unique addresses
  - Unique VMIDs
  - Matching Proxmox and inventory data

### 13. Statix Is Broadly Suppressed

`statix.toml:1-14` disables several useful checks repository-wide.

Re-enable checks incrementally after mechanical cleanup. Retain only suppressions that reflect deliberate project conventions.

### 14. Legacy Flake Compatibility May Be Removable

`default.nix` is the only consumer of `flake-compat`.

If there are no non-flake callers:

- Delete `default.nix`
- Remove the `flake-compat` input from `flake.nix:28-31`
- Reduce lockfile and input maintenance

### 15. Repository Guidance Is Stale

`CLAUDE.md` describes roughly 11 hosts, while the inventory currently declares 28 configurations.

Generate or document host membership from `hosts/inventory.nix` instead of maintaining another manual list.

## Implementation Plan

### Phase 1: Establish Baselines
\
- Record the current evaluated host set.
- Build representative closures:
  - One QEMU server
  - `nixos`
  - `scout`
  - `mac`
  - Each template
- Record closure sizes.
- Record important enabled services.
- Preserve existing dirty changes, especially secrets, firewall, and SOC work.

### Phase 2: Behavior-Preserving Deduplication

- Add shared administrator keys.
- Add `profile-qemu-server`.
- Centralize telemetry-module discovery.
- Add the parameterized QEMU disk function.
- Derive network identity from inventory.
- Simplify affected `modules/computers/*.nix` files.
- Derive Proxmox defaults while preserving existing normalized output.

### Phase 3: Split System Roles

- Move Comin, inventory assertions, locale, and fleet CA out of `thorn-user`.
- Create system, headless, and interactive compositions.
- Migrate servers first without changing audit or telemetry behavior.
- Migrate desktops and templates separately.
- Compare closures before removing packages or services.

### Phase 4: Slim Headless Closures

Remove the following from headless hosts:

- Home Manager
- Stylix
- Plymouth
- Fonts
- YubiKey GUI tools
- Media utilities
- Workstation networking tools

Also:

- Decide whether headless machines still need the `thorn` account.
- Move specialized upstream imports next to their consumers.
- Remove confirmed-unused flake inputs.

### Phase 5: Normalize Metadata

- Make inventory authoritative for machine identity.
- Reduce Proxmox profiles to provisioning-specific data.
- Remove service probes duplicated between inventory and the service catalog.
- Add evaluation-time invariants for every cross-reference.

### Phase 6: Improve Checks

- Add Python, shell, JSON, and metadata checks to flake outputs.
- Keep CI's per-host fresh-process evaluation strategy, which is justified by evaluator memory pressure.
- Run `nix flake check`.
- Dry-build every affected host.

## Worktree Safety

The working tree already contains unrelated edits in:

- `flake.lock`
- Firewall configuration
- `scout`
- SOC configuration
- OpenWrt files

Treat these as concurrent work. Exclude them from the first cleanup patch unless they are directly required by the refactoring.
```

message.txt

10 KB```
### 3. Network Data Has Three Sources of Truth

The same IP address appears in:

- `hosts/inventory.nix`
- `hosts/<name>/networking.nix`
- `hosts/<name>/proxmox.nix`

Make `hosts/inventory.nix` authoritative for:

- Hostname
- Address
- Platform
-= Class
- Deployment status

Add a common static-LAN module that derives:

- `networking.hostName`
- Address
- Gateway
- Prefix
- Nameservers

Host-specific networking files should retain only firewall and routing exceptions.

### 4. SSH Policy and Keys Are Unnecessarily Host-Specific

Eighteen host key files only import `hosts/identity/admin-ssh-keys.nix`, while corresponding computer modules import those shims again.

Refactor this by:

- Moving fleet keys to `hosts/shared/admin-ssh-keys.nix`
- Letting the QEMU/server profile configure root recovery access
- Extending `modules/services/ssh.nix:1-18` to own the complete SSH baseline
- Removing repeated SSH overrides from computer modules
\
### 5. Telemetry Staging Logic Is Duplicated

Telemetry staging logic is copied across ten computer modules, including:
\
- `modules/computers/casebook.nix:3-5`
- `modules/computers/forge.nix:6-7`
- `modules/computers/vault.nix:4-5`

The common server profile should:

- Derive `${hostName}/telemetry.nix`
- Import it when present
\- Select the canary module from inventory metadata

### 6. Disk Layouts Are Mostly Parameterized Copies

`hosts/atlas/disko.nix` and `hosts/casebook/disko.nix` differ primarily in swap size.

Add a small `lib/mk-qemu-disk.nix` function accepting:

- `device`
- `swapSize`

Keep small host-specific files that call this function instead of constructing the complete disk schema repeatedly.

### 7. Proxmox Profiles Repeat Derivable Fields

Files such as the following repeat data that can be derived:

- `hosts/atlas/proxmox.nix:1-10`
- `hosts/casebook/proxmox.nix:1-14`

Repeated fields include:

- Inventory address
- Administrator keys
- Predictable ISO label
- Predictable disk serial

Update `modules/services/proxmox-provisioner.nix:17-110` to derive defaults from:
'\'
- Host name
- VMID
- Inventory
- Shared administrator keys

Host profiles should contain only:

- VMID
- Resource configuration
- Readiness checks
- Genuine overrides

### 8. Global External Module Imports Increase Evaluation Scope

`modules/core/base.nix:5-17` imports ten upstream modules into every configuration.

Move specialized imports to their consumers:

| External module | Consumer                    |
| --------------- | --------------------------- |
| Hyprland        | `desktop-hyprland`          |
| Proxmox         | `services-proxmox`          |
| Lanzaboote      | Secure-boot host or profile |
| Disko           | Disk-managed profiles       |
| Flatpak         | Desktop configurations      |

The following inputs currently appear only in `flake.nix` and the global import list:

- `nix-flatpak`
- `sc0710`
- `scroll-flake`

If no module options intentionally rely on their defaults, remove these inputs after evaluation verification.

### 9. Home Manager Guest Profiles Are Identical

These files are exact duplicates:

- `hosts/proxmox-guest/home.nix`
- `hosts/vmware-guest/home.nix`

Create a shared XFCE guest Home Manager profile. Keep host-specific files only when they contain actual overrides.

### 10. Inventory and Service Catalog Overlap

`hosts/inventory.nix` and `hosts/service-catalog.nix` both store:

- Roles
- FQDNs
- Addresses
- Many identical probe URLs

Define clear ownership:

- Inventory contains machines and their deployment/monitoring enrollment.
- Service catalog contains services, launch URLs, icons, and aliases.
- Service probes are generated from the service catalog.
- Inventory retains only machine-level probes.

Add constructors to `service-catalog.nix` so managed entries:

- Derive `host = inventoryHost`
- Validate that referenced inventory hosts exist

### 11. The Current Baseline Enables Costly Services Everywhere

`modules/services/observability.nix:30-66` enables node-exporter and firewall rules even when `thorn.telemetry.enable` is false.

`modules/services/audit.nix:44-130` and the vendored audit stack are also enabled unconditionally through `thorn-core`.

If this is intentional security policy, make it explicit:

- **Headless production profile:** full audit and node exporter
- **Interactive profile:** session-scoped audit
- **Templates and validation VMs:** opt in or use a lighter validation profile

### 12. Validation Covers Nix but Not Repository Scripts

`modules/core/quality-checks.nix` currently runs:

- Nixfmt
- Statix
- Deadnix

Add flake checks for:

- Python unit tests using:
  ```sh
  python -m unittest discover -p '*_test.py'
  ```
- ShellCheck for the six shell scripts
- JSON parsing for dashboards and workflows
- YAML parsing or Compose validation where practical
- Fleet invariants:
  - Unique service IDs
  - Valid inventory references
  - Unique addresses
  - Unique VMIDs
  - Matching Proxmox and inventory data

### 13. Statix Is Broadly Suppressed

`statix.toml:1-14` disables several useful checks repository-wide.

Re-enable checks incrementally after mechanical cleanup. Retain only suppressions that reflect deliberate project conventions.

### 14. Legacy Flake Compatibility May Be Removable

`default.nix` is the only consumer of `flake-compat`.

If there are no non-flake callers:

- Delete `default.nix`
- Remove the `flake-compat` input from `flake.nix:28-31`
- Reduce lockfile and input maintenance

### 15. Repository Guidance Is Stale

`CLAUDE.md` describes roughly 11 hosts, while the inventory currently declares 28 configurations.

Generate or document host membership from `hosts/inventory.nix` instead of maintaining another manual list.

## Implementation Plan

### Phase 1: Establish Baselines
\
- Record the current evaluated host set.
- Build representative closures:
  - One QEMU server
  - `nixos`
  - `scout`
  - `mac`
  - Each template
- Record closure sizes.
- Record important enabled services.
- Preserve existing dirty changes, especially secrets, firewall, and SOC work.

### Phase 2: Behavior-Preserving Deduplication

- Add shared administrator keys.
- Add `profile-qemu-server`.
- Centralize telemetry-module discovery.
- Add the parameterized QEMU disk function.
- Derive network identity from inventory.
- Simplify affected `modules/computers/*.nix` files.
- Derive Proxmox defaults while preserving existing normalized output.

### Phase 3: Split System Roles

- Move Comin, inventory assertions, locale, and fleet CA out of `thorn-user`.
- Create system, headless, and interactive compositions.
- Migrate servers first without changing audit or telemetry behavior.
- Migrate desktops and templates separately.
- Compare closures before removing packages or services.

### Phase 4: Slim Headless Closures

Remove the following from headless hosts:

- Home Manager
- Stylix
- Plymouth
- Fonts
- YubiKey GUI tools
- Media utilities
- Workstation networking tools

Also:

- Decide whether headless machines still need the `thorn` account.
- Move specialized upstream imports next to their consumers.
- Remove confirmed-unused flake inputs.

### Phase 5: Normalize Metadata

- Make inventory authoritative for machine identity.
- Reduce Proxmox profiles to provisioning-specific data.
- Remove service probes duplicated between inventory and the service catalog.
- Add evaluation-time invariants for every cross-reference.

### Phase 6: Improve Checks

- Add Python, shell, JSON, and metadata checks to flake outputs.
- Keep CI's per-host fresh-process evaluation strategy, which is justified by evaluator memory pressure.
- Run `nix flake check`.
- Dry-build every affected host.

## Worktree Safety

The working tree already contains unrelated edits in:

- `flake.lock`
- Firewall configuration
- `scout`
- SOC configuration
- OpenWrt files

Treat these as concurrent work. Exclude them from the first cleanup patch unless they are directly required by the refactoring.
```

message.txt

10 KB