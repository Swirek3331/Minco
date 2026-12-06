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

      sdlLibraries = with pkgs; [
        sdl3
        sdl3-image
        sdl3-ttf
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

        buildInputs = sdlLibraries ++ runtimeLibraries;

        LD_LIBRARY_PATH = pkgs.lib.makeLibraryPath (sdlLibraries ++ runtimeLibraries);
      };

      packages.${system}.default = pkgs.stdenv.mkDerivation {
        pname = "minco";
        version = "0.1.0";
        src = builtins.path {
          path = ./.;
          name = "minco-source";
        };

        nativeBuildInputs = with pkgs; [ cmake ninja pkg-config makeWrapper ];
        buildInputs = sdlLibraries ++ runtimeLibraries;

        cmakeFlags = [ "-DCMAKE_BUILD_TYPE=Release" ];

        postFixup = ''
          wrapProgram $out/bin/minco \
            --prefix LD_LIBRARY_PATH : ${pkgs.lib.makeLibraryPath (sdlLibraries ++ runtimeLibraries)}
        '';

        meta = with pkgs.lib; {
          description = "Minco";
          platforms = platforms.linux;
        };
      };
    };
}