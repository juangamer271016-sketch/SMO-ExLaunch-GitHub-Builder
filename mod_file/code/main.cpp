 name: Clone exlaunch and switch-tools
        run: |
          rm -rf exlaunch switch-tools
          git clone --depth 1 https://github.com
          git clone --depth 1 https://github.com
          GH="https://github.com"
          git clone --depth 1 "${GH}/shadowninja108/exlaunch.git"
          git clone --depth 1 "${GH}/switchbrew/switch-tools.git"
          cd switch-tools
          ./autogen.sh
          ./configure
          make elf2nso npdmtool
      - name: Build Code & Package RomFS
        run: |
          rm -rf source misc releases pack_switch pack_emu
          mkdir -p releases
          VER="${{ github.ref_name }}"
          mkdir -p "pack_switch/atmosphere/contents/0100000000010000"
          mkdir -p "pack_emu/0100000000010000/SMO-Mod"
          # 1. Compilation du code C++ (si présent dans mod_file/code/)
          if [ -d "mod_file/code" ] && [ "$(ls -A mod_file/code/*.cpp 2>/dev/null)" ]; then
            cp -r exlaunch/source .
            cp -r exlaunch/misc .
            cp mod_file/compiler/heap.cpp source/program/
            cp mod_file/code/* source/program/
            sed -i 's/__attribute__((section(".nx-module-name")))/__attribute__((section(".nx-module-name"), used))/' source/lib/module.cpp
            TOOLS=./switch-tools sh mod_file/compiler/build.sh
            mkdir -p "pack_switch/atmosphere/contents/0100000000010000/exefs"
            cp deploy/subsdk9 deploy/main.npdm "pack_switch/atmosphere/contents/0100000000010000/exefs/"
            mkdir -p "pack_emu/0100000000010000/SMO-Mod/exefs"
            cp deploy/subsdk9 deploy/main.npdm "pack_emu/0100000000010000/SMO-Mod/exefs/"
          fi
          # 2. Ajout des Shaders, Paramètres, etc. (si présents dans mod_file/romfs/)
          if [ -d "mod_file/romfs" ]; then
            mkdir -p "pack_switch/atmosphere/contents/0100000000010000/romfs"
            cp -r mod_file/romfs/. "pack_switch/atmosphere/contents/0100000000010000/romfs/"
            rm -f "pack_switch/atmosphere/contents/0100000000010000/romfs/.gitkeep"
            mkdir -p "pack_emu/0100000000010000/SMO-Mod/romfs"
            cp -r mod_file/romfs/. "pack_emu/0100000000010000/SMO-Mod/romfs/"
            rm -f "pack_emu/0100000000010000/SMO-Mod/romfs/.gitkeep"
          fi
          # 3. Création des archives finales
          (cd pack_switch && zip -r "../releases/${VER}-Switch-Atmosphere.zip" .)
          (cd pack_emu && zip -r "../releases/${VER}-Emulateur.zip" .)
      - name: Upload compiled mods
        uses: actions/upload-artifact@v5
        with:
          name: ${{ github.ref_name }}-Mods
          path: releases/*.zip
