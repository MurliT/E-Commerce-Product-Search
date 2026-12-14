@echo off
echo ========================================================
echo  Building E-Commerce DSA C++ Backend Server
echo ========================================================

g++ -O3 -std=c++17 backend/src/main.cpp backend/src/dsa_engine.cpp dsa/trie.cpp dsa/inverted_index.cpp dsa/hash_map.cpp dsa/bst.cpp dsa/heap.cpp dsa/graph.cpp dsa/sorter.cpp dsa/ranking.cpp dsa/kmeans.cpp -Ibackend/include -Idsa -lws2_32 -o server.exe

if %errorlevel% equ 0 (
    echo [SUCCESS] Backend compiled successfully to server.exe
    echo Starting server...
    server.exe
) else (
    echo [ERROR] Compilation failed!
)
