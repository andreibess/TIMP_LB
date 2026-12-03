# Компилятор и флаги
CXX       = g++
CXXFLAGS  = -std=c++17 -Wall -Wextra -g
INCLUDES  = -I. -ImodeAlphaCipher -ImodeBetaCipher
LDFLAGS   = -lUnitTest++

# Целевой исполняемый файл
TARGET    = LB3_Tests

# Исходники
SRC_MAIN  = main.cpp
SRC_ALPHA = modeAlphaCipher/modeAlphaCipher.cpp
SRC_BETA  = modeBetaCipher/modeBetaCipher.cpp

SRCS      = $(SRC_MAIN) $(SRC_ALPHA) $(SRC_BETA)
OBJS      = $(SRCS:.cpp=.o)

# Правило по умолчанию
all: $(TARGET)

# Линковка
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Компиляция .cpp -> .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Запуск тестов
run: $(TARGET)
	./$(TARGET)

# Очистка
clean:
	rm -f $(OBJS) $(TARGET)
	rm -f modeAlphaCipher/*.o modeBetaCipher/*.o

.PHONY: all clean run
