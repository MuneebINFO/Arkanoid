# Compilateur C++
CXX = g++

CXXFLAGS = -Wall -std=c++17 \
           -Wpedantic -Walloc-zero -Wcast-align -Wconversion \
           -Wctad-maybe-unsupported -Wctor-dtor-privacy -Wdeprecated-copy-dtor \
           -Wduplicated-branches -Wduplicated-cond -Wextra-semi -Wfloat-equal \
           -Wformat-signedness -Wformat=2 -Winit-self -Wlogical-op -Wmismatched-tags \
           -Wnoexcept -Wnon-virtual-dtor -Wnull-dereference -Wold-style-cast \
           -Woverloaded-virtual -Wredundant-tags -Wshadow -Wsign-promo \
           -Wstrict-null-sentinel -Wsuggest-attribute=const -Wsuggest-attribute=noreturn \
           -Wsuggest-final-methods -Wsuggest-final-types -Wsuggest-override \
           -Wswitch-default -Wswitch-enum -Wundef -Wuseless-cast -Wvolatile \
           -Wzero-as-null-pointer-constant -fmax-errors=2

# Liste des fichiers sources
SRC = \
    ../src/main.cpp \
    ../src/view/GameRenderer.cpp \
    ../src/controller/GameController.cpp \
    ../src/utils/Constants.cpp \
    ../src/model/GameObject.cpp \

# Transformation des fichiers .cpp en fichiers .o
OBJ = $(SRC:../src/%.cpp=%.o)

# Dossiers d’inclusion
INC = -I../src -I../src/model -I../src/view -I../src/controller -I../src/utils
LIBS = -lallegro -lallegro_primitives -lallegro_font -lallegro_ttf

game: $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $@ $(LIBS)

# Dossier principale
 %.o: ../src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

# Sous-dossier
model/%.o: ../src/model/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

view/%.o: ../src/view/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

controller/%.o: ../src/controller/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

utils/%.o: ../src/utils/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

# Nettoyage des fichiers générés
clean:
	rm -f $(OBJ) game