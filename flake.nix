# ja tego nie ogarniam
{
  description = "Minco";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs = { nixpkgs, ... }:
    let
      system = "x86_64-linux";
      pkgs = nixpkgs.legacyPackages.${system};

      runtimeLibraries = with pkgs; [
        wayland
        libxkbcommon
        libGL
        vulkan-loader
        libx11
        libxcursor
        libxi
      ];
    in {
      devShells.${system}.default = pkgs.mkShell {
        nativeBuildInputs = with pkgs; [
          cmake
          ninja
          pkg-config
          clang-tools
          gdb
          valgrind
        ];

        buildInputs = with pkgs; [
          sdl3
          sdl3-image
          sdl3-ttf
        ] ++ runtimeLibraries;

        LD_LIBRARY_PATH = pkgs.lib.makeLibraryPath runtimeLibraries;
      };

      packages.${system}.default = pkgs.stdenv.mkDerivation {
        pname = "minco";
        version = "0.1.0";
        src = builtins.path {
          path = ./.;
          name = "minco-source";
        };

        nativeBuildInputs = with pkgs; [ cmake ninja pkg-config ];
        buildInputs = with pkgs; [ sdl3 sdl3-image sdl3-ttf ];

        cmakeFlags = [ "-DCMAKE_BUILD_TYPE=Release" ];
      };
    };
}