CXX = g++
CXXFLAGS = -std=c++14 -Wall -MMD -Iinclude

SRCDIR := src
BUILDDIR := build

EXEC = straights
OBJECTS = $(BUILDDIR)/card.o $(BUILDDIR)/deck.o $(BUILDDIR)/game.o \
          $(BUILDDIR)/player.o $(BUILDDIR)/gameround.o $(BUILDDIR)/main.o \
          $(BUILDDIR)/gamemenu.o $(BUILDDIR)/computer.o $(BUILDDIR)/human.o \
		  $(BUILDDIR)/shuffle.o 
DEPENDS = ${OBJECTS:.o=.d}

${EXEC}: ${OBJECTS}
	${CXX} ${CXXFLAGS} ${OBJECTS} -o ${EXEC}      

# Compile src/foo.cc -> build/foo.o and write deps to build/foo.d
$(BUILDDIR)/%.o: $(SRCDIR)/%.cc
	@mkdir -p $(BUILDDIR)                          
	${CXX} ${CXXFLAGS} -MF $(BUILDDIR)/$*.d -c $< -o $@   

-include ${DEPENDS}

.PHONY: clean
clean:
	rm -f ${OBJECTS} ${EXEC} ${DEPENDS}            
