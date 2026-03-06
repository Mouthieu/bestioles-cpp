# Compiler flags
CXXFLAGS = -Wall -std=c++14 -I .

# Liste des objets
OBJS = main.o Aquarium.o Bestiole.o Milieu.o Gadget.o \
       gadgets/Yeux.o gadgets/Oreilles.o gadgets/Nageoires.o gadgets/Carapace.o gadgets/Geely.o \
	   comportement/Kamikaze.o comportement/Gregaire.o comportement/Peureuse.o comportement/Prevoyante.o comportement/TDI.o

# Règle principale
main : $(OBJS) config.ini
	g++ $(CXXFLAGS) -o main $(OBJS) -lX11 -lpthread

# Compilation générique pour tous les .cpp
%.o : %.cpp
	g++ $(CXXFLAGS) -c $< -o $@

# Nettoyage

clean:
	rm -rf *.o  comportement/*.o gadgets/*.o main

# Git
git : clean
	git status
	git add .
	git commit
