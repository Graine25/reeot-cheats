// Makes reeot_cheats.pkz from the code of the mod

#include <cstdio>

#include "mod_chunks.h"

int main(int argc, char** argv) try {
  const std::string code = argv[1];

  PKPackage pak = PKPackage();
  pak.insert(ModChunks::Root());
  pak.last().insert(ModChunks::File("reeot_cheats.wasm", code));
  ModChunks::Link(pak);
  pak.WriteToFile(argv[2], true);
  return 0;
} catch (const std::exception& error) {
  std::puts(error.what());
  return 1;
}