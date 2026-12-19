NOME = trabalhocg
INCLUDE = -Itinyxml
SRCs= main.cpp imageloader.cpp objloader.cpp personagem.cpp tiro.cpp barril.cpp tinyxml/tinyxml.cpp tinyxml/tinystr.cpp tinyxml/tinyxmlerror.cpp tinyxml/tinyxmlparser.cpp

all:	codigo
codigo: main.cpp
	g++ $(INCLUDE) -o $(NOME) $(SRCs) -lGL -lGLU -lglut
	./trabalhocg
clean:
	rm -f $(NOME)