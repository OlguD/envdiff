#ifndef ENVDIFF_HPP
#define ENVDIFF_HPP

#include <iostream>
#include <fstream>
#include <string>
#include <utility>
#include <map>
#include <vector>
#include <set>
#include <limits>

namespace envdiff {

    inline const std::string RESET   = "\033[0m";
    inline const std::string BOLD    = "\033[1m";
    inline const std::string RED     = "\033[31m";
    inline const std::string GREEN   = "\033[32m";
    inline const std::string YELLOW  = "\033[33m";
    inline const std::string CYAN    = "\033[36m";
    inline const std::string GRAY    = "\033[90m";

    struct EnvEntry {
        std::string line;
        int line_num = 1;
    };

    inline std::map<std::string, EnvEntry> parseFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file) {
            std::cerr << RED << "Unable to open file: " << filename << RESET << std::endl;
            return {};
        }

        std::map<std::string, EnvEntry> env_vars;
        std::string line;
        EnvEntry entry;
        size_t pos;
        std::string key;

        while (std::getline(file, line)) {
            if (line.empty() || line[0] == '#') {
                entry.line_num += 1;
                continue;
            }
            pos = line.find('=');
            if (pos == std::string::npos) {
                entry.line_num += 1;
                continue;
            }
            key = line.substr(0, pos);
            entry.line = line.substr(pos + 1);
            env_vars[key] = entry;
            entry.line_num += 1;
        }
        file.close();
        return env_vars;
    }

    inline void compareEnvFiles(const std::vector<std::string>& filenames, 
                                const std::vector<std::map<std::string, EnvEntry>>& allEnvs) {
        if (allEnvs.size() < 2) return;

        const auto& baseEnv = allEnvs[0];

        for (size_t i = 1; i < allEnvs.size(); ++i) {
            std::cout << "\n" << BOLD << CYAN << "==========================================" << RESET << "\n";
            std::cout << BOLD << CYAN << "  " << filenames[0] << "  vs  " << filenames[i] << RESET << "\n";
            std::cout << BOLD << CYAN << "==========================================" << RESET << "\n";
            
            const auto& targetEnv = allEnvs[i];
            bool hasDifferences = false;

            for (const auto& base_var : baseEnv) {
                std::string key = base_var.first;
                EnvEntry base_entry = base_var.second;

                auto it = targetEnv.find(key);
                if (it == targetEnv.end()) {
                    hasDifferences = true;
                    std::cout << BOLD << RED << "  [MISSING]   " << RESET 
                              << BOLD << key << RESET 
                              << GRAY << " -> (" << filenames[0] << " Line: " << base_entry.line_num << ")" << RESET << "\n";
                } else if (it->second.line != base_entry.line) {
                    hasDifferences = true;
                    std::cout << BOLD << YELLOW << "  [DIFFERENT] " << RESET 
                              << BOLD << key << RESET << "\n"
                              << "              " << CYAN << filenames[0] << GRAY << " (Line " << base_entry.line_num << "): " << RESET << base_entry.line << "\n"
                              << "              " << CYAN << filenames[i] << GRAY << " (Line " << it->second.line_num << "): " << RESET << it->second.line << "\n";
                }
            }

            for (const auto& target_var : targetEnv) {
                std::string key = target_var.first;
                EnvEntry target_entry = target_var.second;

                if (baseEnv.find(key) == baseEnv.end()) {
                    hasDifferences = true;
                    std::cout << BOLD << GREEN << "  [EXTRA]     " << RESET 
                              << BOLD << key << RESET 
                              << GRAY << " -> (Only in " << filenames[i] << " Line: " << target_entry.line_num << ")" << RESET << "\n";
                }
            }

            if (!hasDifferences) {
                std::cout << BOLD << GREEN << "  ✔ All variables match identically!" << RESET << "\n";
            }
        }
    }

    inline void createMergedEnvFile(const std::vector<std::string>& filenames, 
                                    const std::vector<std::map<std::string, EnvEntry>>& allEnvs) {
        if (allEnvs.empty()) return;

        std::map<std::string, std::map<std::string, std::string>> uniqueEntries;

        for (size_t i = 0; i < allEnvs.size(); ++i) {
            const auto& currentEnv = allEnvs[i];
            const std::string& currentFile = filenames[i];

            for (const auto& item : currentEnv) {
                const std::string& key = item.first;
                const std::string& val = item.second.line;

                if (uniqueEntries[key].find(val) == uniqueEntries[key].end()) {
                    uniqueEntries[key][val] = currentFile;
                }
            }
        }

        if (uniqueEntries.empty()) return;

        std::string answer;
        std::cout << "\n" << BOLD << YELLOW << "Create a new .env file with unique values from all files? (y/n): " << RESET;
        std::cin >> answer;

        if (answer == "y" || answer == "Y") {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::string newFilename;
            std::cout << CYAN << "Enter new filename (Default: .env.merged): " << RESET;
            std::getline(std::cin, newFilename);
            if (newFilename.empty()) {
                newFilename = ".env.merged";
            }

            std::ofstream outFile(newFilename);
            if (!outFile) {
                std::cerr << RED << "Unable to create file: " << newFilename << RESET << "\n";
                return;
            }

            int writtenLines = 0;
            for (const auto& entry : uniqueEntries) {
                const std::string& key = entry.first;
                const auto& valMap = entry.second;

                if (valMap.size() == 1) {
                    auto it = valMap.begin();
                    outFile << key << "=" << it->first << "\n";
                    writtenLines++;
                } else {
                    outFile << "# Warning: '" << key << "' has different values across files:\n";
                    bool isFirst = true;
                    for (const auto& valPair : valMap) {
                        if (isFirst) {
                            outFile << key << "=" << valPair.first << " # (" << valPair.second << ")\n";
                            isFirst = false;
                        } else {
                            outFile << "# " << key << "=" << valPair.first << " # (" << valPair.second << ")\n";
                        }
                        writtenLines++;
                    }
                }
            }

            outFile.close();
            std::cout << BOLD << GREEN << "✔ '" << newFilename << "' created successfully! (" 
                      << writtenLines << " entries written)" << RESET << "\n";
        } else {
            std::cout << GRAY << "File creation cancelled." << RESET << "\n";
        }
    }

} // namespace envdiff

#endif // ENVDIFF_HPP
