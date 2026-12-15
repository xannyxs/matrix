{
  description = "Enter the Matrix - linear algebra library (C++20)";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs =
    { self, nixpkgs }:
    let
      systems = [
        "x86_64-linux"
        "aarch64-linux"
        "x86_64-darwin"
        "aarch64-darwin"
      ];
      forAllSystems = f: nixpkgs.lib.genAttrs systems (system: f nixpkgs.legacyPackages.${system});
    in
    {
      devShells = forAllSystems (pkgs: {
        default = pkgs.mkShell {
          packages = with pkgs; [
            # Build
            clang
            gcc
            gnumake

            # Tooling: clangd/clang-format, compile_commands.json generation, debugging
            clang-tools
            bear
            gdb

            # Tests (test.py)
            (python313.withPackages (ps: [ ps.numpy ]))

            # Docs (docs/)
            mdbook

            # Reading the subject PDF (pdftotext)
            poppler-utils
          ];
        };
      });
    };
}
