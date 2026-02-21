#include "../include/utils.h"
#include "fmt/color.h"
#include "git2.h"
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;
namespace zeta::utils
{
void createDir(const std::string &path)
{
  try
  {
    if (fs::create_directories(path))
    {
      fmt::print("{} `{}`\n",
                 fmt::styled("Created", fmt::fg(fmt::terminal_color::green) |
                                            fmt::emphasis::bold),
                 path);
    }
    else
    {
      fmt::print(
          "{} `{}`\n",
          fmt::styled("Directory Exists", fmt::fg(fmt::terminal_color::green) |
                                              fmt::emphasis::bold),
          path);
    }
  }
  catch (const fs::filesystem_error &e)
  {
    fmt::print("{} Creating `{}`: {}\n",
               fmt::styled("Error", fmt::fg(fmt::terminal_color::red) |
                                        fmt::emphasis::bold),
               path, e.what());
  }
}
void createFile(const std::string &path)
{
  std::ofstream file{path};
  if (file)
  {
    fmt::print("{} `{}`\n",
               fmt::styled("Created", fmt::fg(fmt::terminal_color::green) |
                                          fmt::emphasis::bold),
               path);
  }
  else
  {
    fmt::print("{} Creating `{}`\n",
               fmt::styled("Error", fmt::fg(fmt::terminal_color::red) |
                                        fmt::emphasis::bold),
               path);
  }
}
void createFile(const std::string &path, const std::string &content)
{
  std::ofstream file{path};
  if (file)
  {
    file << content << std::endl;
    fmt::print("{} `{}`\n",
               fmt::styled("Created", fmt::fg(fmt::terminal_color::green) |
                                          fmt::emphasis::bold),
               path);
  }
  else
  {
    fmt::print("{} Creating `{}`\n",
               fmt::styled("Error", fmt::fg(fmt::terminal_color::red) |
                                        fmt::emphasis::bold),
               path);
  }
}
void gitInit(const std::string &path)
{
  git_libgit2_init();

  git_repository_init_options opts = GIT_REPOSITORY_INIT_OPTIONS_INIT;
  opts.initial_head = "main";

  git_repository *repo = nullptr;
  int err = git_repository_init_ext(&repo, path.c_str(), &opts);

  if (err < 0)
  {
    fmt::print("{} {}\n",
               fmt::styled("Error", fmt::fg(fmt::terminal_color::red) |
                                        fmt::emphasis::bold),
               git_error_last()->message);
  }
  else
  {
    fmt::print("{} `{}`\n",
               fmt::styled("Initialized", fmt::fg(fmt::terminal_color::green) |
                                              fmt::emphasis::bold),
               path);
  }

  if (repo)
  {
    git_repository_free(repo);
  }
  git_libgit2_shutdown();
}
} // namespace zeta::utils
