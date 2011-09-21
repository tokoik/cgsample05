CFLAGS	= -I/usr/X11R6/include -DX11 -Wall
LDLIBS	= -L/usr/X11R6/lib -lglut -lGLU -lGL -lm
TARGET	= cgsample05
OBJECTS	= main.o cgsample05.o

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) -o $@ $(OBJECTS) $(LDLIBS)

clean:
	-rm -f $(TARGET) *.o *~
