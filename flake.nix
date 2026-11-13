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
        gcc gdb platformio-core stlink
      ];
      multiPkgsdefault = with pkgs; [
        udev
      ];

      rootCheck = "test -e ./flake.nix || (echo 'Run from root of repository' ; exit 1)";
      stm-port = "--port /dev/serial/by-id/usb-STMicroelectronics_STM32_STLink_0672FF555185754867130940-if02";
    in
    {
      devShells = {
        default = self'.devShells.c;
        c = (pkgs.buildFHSEnv {
          name = "c-dev";
          targetPkgs = pkgs: targetPkgsDefault;
          multiPkgs = pkgs: multiPkgsdefault;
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
            gcc ./src/main.c -o ./out/main
          '';
        };
        run = pkgs.writeShellApplication {
          name = "compile";
          runtimeInputs = targetPkgsDefault;
          text = ''
            ${rootCheck}
            ${lib.getExe self'.packages.compile}
            ./out/main
          '';
        };
        upload = pkgs.writeShellApplication {
          name = "upload";
          runtimeInputs = targetPkgsDefault;
          text = ''
            ${rootCheck}
            ${lib.getExe self'.packages.compile}
            platformio run ${stm-port}
          '';
        };
      };
    };
  };
}

