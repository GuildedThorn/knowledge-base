---
summary: "ThornixOS desktop profiles: 4 modules for desktop configuration."
status: active
tags: [reference, systems, thornixos, desktop, profiles]
private: false
---

# ThornixOS Desktop Profiles

## gnome-x11

**Module**: `desktop-gnome-x11`  
**Source**: `modules/desktop/gnome-x11.nix`  
```nix
{
  nixos.modules.desktop-gnome-x11 =
    { config, pkgs, ... }:
    {
      services.xserver.enable = true;
      services.displayManager.gdm.enable = true;
      services.desktopManager.gnome.enable = true;
      services.xserver.videoDrivers = [ "vmware" ];
      environment.systemPackages = with pkgs; [
        polkit_gnome
        gtk-layer-shell
      ];
      xdg.portal = {
        xdgOpenUsePortal = true;
        enable = true;
        extraPortals = [
          pkgs.xdg-desktop-portal-gnome
          pkgs.xdg-desktop-portal-gtk
        ];
      };
      services.gnome.gnome-browser-connector.enable = true;
    };
}
```

---

## hyprland

**Module**: `desktop-hyprland`  
**Source**: `modules/desktop/hyprland.nix`  
```nix
{ inputs, ... }:
{
  nixos.modules.desktop-hyprland =
    {
      pkgs,
      ...
    }:
    let
      rice = import ../../lib/rice.nix;
      inherit (rice) colors geometry;
      thornixMark = rice.branding.svg pkgs;
      hyprlandPkg = (import ../../lib/hyprland-pkg.nix) { inherit inputs pkgs; };
      regreetWallpaper = pkgs.fetchurl {
        url = "https://raw.githubusercontent.com/orangci/walls-catppuccin-mocha/master/black-hole.png";
        hash = "sha256-2dl0PP6Ny6i4ImwT97hguoS76X9v96zJJkiTOHrHBFs=";
      };
    in
    {
      programs.hyprland = {
        enable = true;
        package = hyprlandPkg;
        portalPackage =
          inputs.hyprland.packages.${pkgs.stdenv.hostPlatform.system}.xdg-desktop-portal-hyprland;
        withUWSM = true;
        xwayland.enable = true;
      };
      xdg.portal = {
        enable = true;
        xdgOpenUsePortal = true;
        extraPortals = [ pkgs.xdg-desktop-portal-gtk ];
```

---

## kde-wle

**Module**: `desktop-kde-wle`  
**Source**: `modules/desktop/kde-wle.nix`  
```nix
{
  nixos.modules.desktop-kde-wle =
    { config, pkgs, ... }:
    {
      services = {
        desktopManager.plasma6.enable = true;
        displayManager.sddm.enable = true;
        displayManager.sddm.wayland.enable = true;
      };
      environment.systemPackages = with pkgs; [
        kdePackages.discover # Optional: Software center for Flatpaks/firmware updates
        kdePackages.kcalc # Calculator
        kdePackages.kcharselect # Character map
        kdePackages.kclock # Clock app
        kdePackages.kcolorchooser # Color picker
        kdePackages.kolourpaint # Simple paint program
        kdePackages.ksystemlog # System log viewer
        kdePackages.sddm-kcm # SDDM configuration module
        kdiff3 # File/directory comparison tool
        kdePackages.isoimagewriter # Write hybrid ISOs to USB
        kdePackages.partitionmanager # Disk and partition management
        hardinfo2 # System benchmarks and hardware info
        wayland-utils # Wayland diagnostic tools
        wl-clipboard # Wayland copy/paste support
        vlc # Media player
      ];
    };
}
```

---

## xfce-i3

**Module**: `desktop-xfce-i3`  
**Source**: `modules/desktop/xfce-i3.nix`  
```nix
{
  nixos.modules.desktop-xfce-i3 =
    {
      config,
      lib,
      pkgs,
      ...
    }:
    let
      managedSession = config.home-manager.users.thorn.thorn.desktop.xfceI3.enable;
    in
    {
      services.xserver = {
        enable = true;
        desktopManager = {
          xterm.enable = false;
          xfce = {
            enable = true;
            noDesktop = true;
            enableXfwm = false;
          };
        };
        windowManager.i3 = {
          enable = true;
          extraPackages = with pkgs; [
            rofi # application launcher most people use
            i3status # gives you the default i3 status bar
            i3blocks # if you are planning on using i3blocks over i3status
          ];
        };
```

---

