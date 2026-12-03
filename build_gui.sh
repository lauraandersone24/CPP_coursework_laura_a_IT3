#!/bin/bash
# Logu (GUI) versija ar FLTK
clang++ -std=c++17 -Wall gui.cpp kripto.cpp $(fltk-config --cxxflags) -I/opt/homebrew/opt/openssl@3/include $(fltk-config --ldflags) -L/opt/homebrew/opt/openssl@3/lib -lcrypto -o crypto_gui
