CXX = g++
CXXFLAGS = -O2 -std=c++17 -Ibackend/include -Idsa -pthread
TARGET = server

SRCS = backend/src/main.cpp \
       backend/src/dsa_engine.cpp \
       dsa/trie.cpp \
       dsa/inverted_index.cpp \
       dsa/hash_map.cpp \
       dsa/bst.cpp \
       dsa/heap.cpp \
       dsa/graph.cpp \
       dsa/sorter.cpp \
       dsa/ranking.cpp \
       dsa/kmeans.cpp

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET) server.exe

run: $(TARGET)
	./$(TARGET)
