CC = gcc
CFLAGS = -Wall -Wextra
THREAD_LIB = -lpthread

SRC_DIR = web-server
BUILD_DIR = web-server

# Source files
SINGLE_SRC = $(SRC_DIR)/singlethreaded.c
MULTI_SRC  = $(SRC_DIR)/multithreaded.c
THREADPOOL_SRC = $(SRC_DIR)/thread-pool.c
OWN_TP_SRC = $(SRC_DIR)/own-thread-pool.c

PARSER_SRC = request-parser.c
THREADPOOL_LIB_SRC = C-Thread-Pool/thpool.c

# Binaries
SINGLE = $(BUILD_DIR)/single
MULTI  = $(BUILD_DIR)/multi
TP     = $(BUILD_DIR)/threadpool-server
OWN = $(BUILD_DIR)/own-thp

all: $(SINGLE) $(MULTI) $(TP)

$(SINGLE): $(SINGLE_SRC) $(PARSER_SRC)
	$(CC) $(CFLAGS) $(SINGLE_SRC) $(PARSER_SRC) -o $(SINGLE)

$(MULTI): $(MULTI_SRC) $(PARSER_SRC)
	$(CC) $(CFLAGS) $(MULTI_SRC) $(PARSER_SRC) -o $(MULTI) $(THREAD_LIB)

$(TP): $(THREADPOOL_SRC) $(PARSER_SRC) $(THREADPOOL_LIB_SRC)
	$(CC) $(CFLAGS) $(THREADPOOL_SRC) $(PARSER_SRC) $(THREADPOOL_LIB_SRC) -o $(TP) $(THREAD_LIB)

$(OWN): $(OWN_TP_SRC) $(PARSER_SRC)
	$(CC) $(CFLAGS) $(OWN_TP_SRC) $(PARSER_SRC) -o $(OWN) $(THREAD_LIB)

run-single: $(SINGLE)
	./$(SINGLE)

run-multi: $(MULTI)
	./$(MULTI)

run-tp: $(TP)
	./$(TP)

run-own: $(OWN)
	./$(OWN)
	
clean:
	rm -f $(SINGLE) $(MULTI) $(TP)

.PHONY: all run-single run-multi run-tp clean



