{
  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs/nixpkgs-unstable";

    flake-parts = {
      url = "github:hercules-ci/flake-parts";
      inputs.nixpkgs-lib.follows = "nixpkgs";
    };
  };

  outputs = { ... } @ inputs:
  inputs.flake-parts.lib.mkFlake { inherit inputs; } {
    systems = [ "x86_64-linux" ];

    perSystem = { self', system, ... }:
    let
      pkgs = import inputs.nixpkgs { inherit system; };
      lib = pkgs.lib;

      targetPkgsDefault = with pkgs; [
        gcc gdb bear
      ];

      rootCheck = "test -e ./flake.nix || (echo 'Run from root of repository' ; exit 1)";
    in
    {
      devShells = {
        default = self'.devShells.c;
        c = (pkgs.buildFHSEnv {
          name = "c-dev";
          targetPkgs = pkgs: targetPkgsDefault;
        }).env;
      };
      packages = {
        default = self'.packages.run;
        compile = pkgs.writeShellApplication {
          name = "compile";
          runtimeInputs = targetPkgsDefault;
          text = ''
            ${rootCheck}
            mkdir -p ./out/
            bear -- gcc -o ./out/main -I./inc/ ./src/*.c
          '';
        };
        run = pkgs.writeShellApplication {
          name = "run";
          runtimeInputs = targetPkgsDefault;
          text = ''
            ${rootCheck}
            ${lib.getExe self'.packages.compile}
            ./out/main
          '';
        };
      };
    };
  };
}

