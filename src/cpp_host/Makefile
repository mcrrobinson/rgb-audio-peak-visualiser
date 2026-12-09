LINKFLAGS=-lWs2_32
INCLUDEPATHS=-I"C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Tools\MSVC\14.28.29910\atlmfc\include"

build:
	g++ client/main.cpp -o client $(LINKFLAGS) $(INCLUDEPATHS) -std=c++11
	g++ server/main.cpp -o server $(LINKFLAGS) -std=c++11

client:
	g++ client/main.cpp -o client $(LINKFLAGS) -std=c++11

server:
	g++ server/main.cpp -o server $(LINKFLAGS) -std=c++11