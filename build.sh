#!/bin/bash
# Termināļa versija
clang++ -std=c++17 -Wall main.cpp terminal.cpp kripto.cpp -I/opt/homebrew/opt/openssl@3/include -L/opt/homebrew/opt/openssl@3/lib -lcrypto -o crypto_app