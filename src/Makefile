CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g -fsanitize=address,undefined
LDFLAGS = -fsanitize=address,undefined

OBJS = main.o fieldIO.o session.o robot.o cell.o player.o entity.o gui.o factory.o \
       abilities/heal.o abilities/teleport.o abilities/roundPush.o abilities/shoot.o \
	   statuses/slow.o statuses/overload.o statuses/burn.o statuses/shield.o statuses/itemPickup.o \
	   inventory/healItem.o inventory/attackItem.o inventory/energyItem.o

BUILD = .build
OBJECTS = $(addprefix $(BUILD)/,$(OBJS))

game: $(BUILD)/game

$(BUILD)/game: $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $@ $(LDFLAGS)

$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf $(BUILD)

-include $(OBJECTS:.o=.d)

.PHONY: clean game
