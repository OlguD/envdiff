#!/bin/bash
set -e

echo "Downloading and compiling envdiff..."
git clone --depth 1 https://github.com/OlguD/envdiff.git /tmp/envdiff_install
cd /tmp/envdiff_install
g++ -std=c++17 -O3 -Iinclude src/main.cpp -o envdiff
sudo mv envdiff /usr/local/bin/envdiff
rm -rf /tmp/envdiff_install

echo "✔ Installation complete! You can now use 'envdiff' anywhere."
