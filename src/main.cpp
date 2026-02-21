#include "../include/utils.h"
#include "../include/config.h"

int main (int argc, char *argv[])
{
  using namespace zeta;
  if (argc < 2)
  {
    exit(1);
  }

  std::string parent = argv[1];
  Config config(parent);

  std::string include = parent + "/include";
  std::string src = parent + "/src";
  std::string garbage = parent + "/garbage";
  std::string build = parent + "/build";

  utils::createDir(parent);
  utils::createDir(include);
  utils::createDir(src);
  utils::createDir(garbage);
  utils::createDir(build);

  std::string clangFormat = parent + "/.clang-format";
  std::string gitIgnore = parent + "/.gitignore";
  std::string makefile = parent + "/Makefile";
  std::string mainFile = src + "/main.cpp";

  utils::createFile(clangFormat, config.clangFormat);
  utils::createFile(gitIgnore, config.gitIgnore);
  utils::createFile(makefile, config.makefile);
  utils::createFile(mainFile, config.mainFile);

  utils::gitInit(parent);
  return 0;
}
