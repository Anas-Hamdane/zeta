#pragma once
#include <string>

namespace zeta::utils
{
void createDir(const std::string &path);
void createFile(const std::string &path);
void createFile(const std::string &path, const std::string& content);
void gitInit(const std::string &path);
} // namespace zeta::utils
