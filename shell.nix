{
  pkgs ? import <nixpkgs> { },
}:

pkgs.mkShell {
  buildInputs = with pkgs; [
    gcc
    gnumake
    clang
    clang-tools
    bear

    python313
    python313Packages.numpy

    mdbook
  ];
}
