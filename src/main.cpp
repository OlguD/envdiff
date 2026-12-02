#include "envdiff.hpp"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << envdiff::BOLD << envdiff::RED << "Usage: " << envdiff::RESET 
                  << argv[0] << " <file1> <file2> [file3 ...]\n";
        std::cerr << envdiff::GRAY << "Example: " << argv[0] << " .env .env.prod .env.local\n" << envdiff::RESET;
        return 1;
    }

    std::vector<std::string> filenames;
    for (int i = 1; i < argc; ++i) {
        filenames.push_back(argv[i]);
    }

    std::vector<std::map<std::string, envdiff::EnvEntry>> allEnvs;
    for (const auto& filename : filenames) {
        allEnvs.push_back(envdiff::parseFile(filename));
    }

    envdiff::compareEnvFiles(filenames, allEnvs);
    envdiff::createMergedEnvFile(filenames, allEnvs);

    return 0;
}
