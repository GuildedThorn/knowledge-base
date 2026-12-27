{ pkgs ? import <nixpkgs> {} }:
pkgs.mkShell {
  packages = with pkgs; [
    gcc gnumake python3 binutils gdb llvmPackages.clang-unwrapped lld qemu
  ];
  # The native Nix Clang wrapper adds host hardening flags that are unsuitable
  # for a bare-metal RV64 target. Select the raw cross-capable compiler exactly.
  CLANG = "${pkgs.llvmPackages.clang-unwrapped}/bin/clang";
}
