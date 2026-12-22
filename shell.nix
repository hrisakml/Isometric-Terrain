{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  packages = with pkgs; [
    gcc
    gnumake
    git
    cmake
    pkg-config
    sfml        # SFML 3
    clang-tools
  ];

  buildInputs = with pkgs; [
    libGL
    libGLU
    libglvnd
    xorg.libX11
    xorg.libXrandr
    xorg.libXcursor
    xorg.libXi
    xorg.libXext
    udev
    freetype
  ];

  # lets the built game find libGL at runtime
  LD_LIBRARY_PATH = pkgs.lib.makeLibraryPath [ pkgs.libGL pkgs.libglvnd ];
}
