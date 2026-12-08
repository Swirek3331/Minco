# tegot tez
{
  description = "Minco";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs = { self, nixpkgs }:
    let
      supportedSystems = [ "x86_64-linux" "aarch64-linux" ];
      forAllSystems = nixpkgs.lib.genAttrs supportedSystems;

      runtimeLibraries = pkgs: with pkgs; [
        wayland
        libxkbcommon
        libGL
        vulkan-loader
        libx11
        libxcursor
        libxi
      ];

      sdlLibraries = pkgs: with pkgs; [
        sdl3
        sdl3-image
        sdl3-ttf
      ];
    in {
      devShells = forAllSystems (system:
        let
          pkgs = nixpkgs.legacyPackages.${system};
          libraries = (sdlLibraries pkgs) ++ (runtimeLibraries pkgs);
        in {
          default = pkgs.mkShell {
            nativeBuildInputs = with pkgs; [
              cmake
              ninja
              pkg-config
              clang-tools
              gdb
              valgrind
            ];

            buildInputs = libraries;

            LD_LIBRARY_PATH = pkgs.lib.makeLibraryPath libraries;
          };
        });

      packages = forAllSystems (system:
        let
          pkgs = nixpkgs.legacyPackages.${system};
          libraries = (sdlLibraries pkgs) ++ (runtimeLibraries pkgs);
        in {
          default = pkgs.stdenv.mkDerivation {
            pname = "minco";
            version = "0.1.0";
            src = nixpkgs.lib.cleanSource ./.;

            strictDeps = true;
            nativeBuildInputs = with pkgs; [ cmake ninja pkg-config makeWrapper ];
            buildInputs = libraries;

            cmakeFlags = [ "-DCMAKE_BUILD_TYPE=Release" ];

            postFixup = ''
              wrapProgram $out/bin/minco \
                --prefix LD_LIBRARY_PATH : ${pkgs.lib.makeLibraryPath libraries}
            '';

            meta = with pkgs.lib; {
              description = "Minco";
              platforms = platforms.linux;
              mainProgram = "minco";
            };
          };
        });

      apps = forAllSystems (system: {
        default = {
          type = "app";
          program = "${self.packages.${system}.default}/bin/minco";
        };
      });
    };
}