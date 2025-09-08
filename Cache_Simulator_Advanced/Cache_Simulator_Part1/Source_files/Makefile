CXX = g++
CXXFLAGS = -std=c++14 -Wall -Wextra -O2 -g

SOURCES = CacheConfig.cpp \
          ReplacementPolicies.cpp \
          CacheStatistics.cpp \
          AdvancedCache.cpp \
          TraceProcessor.cpp \
          CacheSimulator.cpp \
          MainMemory.cpp \
          AdvancedProcessor.cpp

OBJECTS = $(SOURCES:.cpp=.o)
TARGET = AdvancedCacheSimulator

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

test: $(TARGET)
	./$(TARGET)

.PHONY: all clean test

# Dependencies
CacheConfig.o: CacheConfig.h
ReplacementPolicies.o: ReplacementPolicies.h
CacheStatistics.o: CacheStatistics.h
AdvancedCache.o: AdvancedCache.h CacheConfig.h ReplacementPolicies.h CacheStatistics.h MainMemory.h
TraceProcessor.o: TraceProcessor.h AdvancedCache.h
CacheSimulator.o: CacheSimulator.h AdvancedCache.h TraceProcessor.h MainMemory.h
MainMemory.o: MainMemory.h
AdvancedProcessor.o: CacheSimulator.h