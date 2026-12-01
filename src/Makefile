CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g -fsanitize=address,undefined
LDFLAGS = -fsanitize=address,undefined

OBJS = main.o fieldIO.o game.o robot.o cell.o player.o entity.o gui.o factory.o \
       abilities/heal.o abilities/teleport.o abilities/roundPush.o abilities/shoot.o \
	   statuses/slow.o statuses/overload.o statuses/burn.o statuses/shield.o statuses/itemPickup.o \
	   inventory/healItem.o inventory/attackItem.o inventory/energyItem.o

game: $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o game $(LDFLAGS)

%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf *.o abilities/*.o statuses/*.o inventory/*.o game

.PHONY: clean