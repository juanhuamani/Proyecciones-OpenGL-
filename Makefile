CXX = g++
CXXFLAGS = -Wall -g
LDFLAGS = -lGL -lGLU -lglut

all: ejercicio-1 ejercicio-2 ejercicio-3 ejercicio-4

ejercicio-1: ejercicio-1.cpp
	$(CXX) $(CXXFLAGS) -o ejercicio-1 ejercicio-1.cpp $(LDFLAGS)

ejercicio-2: ejercicio-2.cpp
	$(CXX) $(CXXFLAGS) -o ejercicio-2 ejercicio-2.cpp $(LDFLAGS)

ejercicio-3: ejercicio-3.cpp
	$(CXX) $(CXXFLAGS) -o ejercicio-3 ejercicio-3.cpp $(LDFLAGS)

ejercicio-4: ejercicio-4.cpp
	$(CXX) $(CXXFLAGS) -o ejercicio-4 ejercicio-4.cpp $(LDFLAGS)

clean:
	rm -f ejercicio-1 ejercicio-2 ejercicio-3 ejercicio-4
