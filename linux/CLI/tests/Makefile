# Makefile for running tests

GTEST_DIR = googletest/googletest-1.14.0/googletest
USER_DIR = .
COMMON_DIR = ../../../Common
PBKDF2_DIR = ../../../Common/pbkdf2

CPPFLAGS += -isystem $(GTEST_DIR)/include
CXXFLAGS += -g -Wall -Wextra -pthread -std=c++11
CFLAGS += -g -Wall -Wextra -pthread -std=c11
INCLUDES = -I$(COMMON_DIR) -I$(PBKDF2_DIR) -I$(GTEST_DIR)

# All Google Test headers.  Usually you shouldn't change this
GTEST_HEADERS = $(GTEST_DIR)/include/gtest/*.h \
                $(GTEST_DIR)/include/gtest/internal/*.h

# House-keeping build targets.

all : run_tests

clean :
	rm -f run_tests gtest.a gtest_main.a *.o

# Builds gtest.a and gtest_main.a.

# Usually you shouldn't tweak such internal variables, indicated by a
# trailing _.
GTEST_SRCS_ = $(GTEST_DIR)/src/*.cc $(GTEST_DIR)/src/*.h $(GTEST_HEADERS)

# For simplicity and to avoid depending on Google Test's
# implementation details, the dependencies specified below are
# conservative and not optimized.  This is fine as Google Test
# compiles fast and for ordinary users its source rarely changes.
gtest-all.o : $(GTEST_SRCS_)
	$(CXX) $(CPPFLAGS) -I$(GTEST_DIR) $(CXXFLAGS) -c \
            $(GTEST_DIR)/src/gtest-all.cc

gtest_main.o : $(GTEST_SRCS_)
	$(CXX) $(CPPFLAGS) -I$(GTEST_DIR) $(CXXFLAGS) -c \
            $(GTEST_DIR)/src/gtest_main.cc

gtest.a : gtest-all.o
	$(AR) $(ARFLAGS) $@ $^

gtest_main.a : gtest-all.o gtest_main.o
	$(AR) $(ARFLAGS) $@ $^

# Builds a sample test.  A test should link with either gtest.a or
# gtest_main.a, depending on whether it defines its own main()
# function.

test_main.o : $(USER_DIR)/test_main.cpp $(GTEST_HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(INCLUDES) -c $(USER_DIR)/test_main.cpp

test_pbkdf2.o : $(USER_DIR)/test_pbkdf2.cpp $(PBKDF2_DIR)/pbkdf2.h $(GTEST_HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(INCLUDES) -c $(USER_DIR)/test_pbkdf2.cpp

# Compile dependencies from source
pbkdf2.o : $(PBKDF2_DIR)/pbkdf2.c $(PBKDF2_DIR)/pbkdf2.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(INCLUDES) -c $(PBKDF2_DIR)/pbkdf2.c

hmac.o : $(PBKDF2_DIR)/hmac.c $(PBKDF2_DIR)/hmac.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(INCLUDES) -c $(PBKDF2_DIR)/hmac.c

chash.o : $(PBKDF2_DIR)/chash.c $(PBKDF2_DIR)/chash.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(INCLUDES) -c $(PBKDF2_DIR)/chash.c

sha1.o : $(PBKDF2_DIR)/sha1.c $(PBKDF2_DIR)/sha1.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(INCLUDES) -c $(PBKDF2_DIR)/sha1.c

blockwise.o : $(PBKDF2_DIR)/blockwise.c $(PBKDF2_DIR)/blockwise.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(INCLUDES) -c $(PBKDF2_DIR)/blockwise.c

# Linking the test executable
run_tests : test_main.o test_pbkdf2.o gtest-all.o pbkdf2.o hmac.o chash.o sha1.o blockwise.o
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -lpthread $^ -o $@
