NAME_FILE = pdt

OBJ_FULL = 	main.o \
			func.o

OBJ =

CC_BASE = gcc
LD_BASE = gcc
LIBS=


# --- Configuration des commandes ---
CC = $(CC_BASE) -c
CFLAGS = -Werror -Wall -Wextra -MMD  
LD = $(LD_BASE)

TARGET = $(NAME_FILE)
all: $(TARGET)



OBJ = $(OBJ_FULL)

model_test = no
ifeq ($(model_test),yes)
OBJ = $(OBJ_model)
endif

# Règle de compilation des .o
%.o : %.c
	$(CC) $(CFLAGS) $< -o $@ 

# Règle d'édition de liens
$(TARGET) : $(OBJ)
	$(LD) $^ -o $@ -lm

clean:
	rm *.d *.o \
		$(NAME_FILE) \
		*.gcno \
		*.gcda *.gcov *.info *.log -r out -f


include $(wildcard *.d)
