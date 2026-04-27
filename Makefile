NAME        = gnl_test

CC          = cc
CFLAGS      = -Wall -Wextra -Werror

# Standard Buffer Size, falls nichts anderes angegeben wird
BUFFER_SIZE = 1

# --- Verzeichnisse ---
OBJ_DIR     = obj

# --- Mandatory Dateien ---
SRCS        = main.c get_next_line.c get_next_line_utils.c
OBJS        = $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))

# --- Bonus Dateien ---
BONUS_SRCS  = main.c get_next_line_bonus.c get_next_line_utils_bonus.c
BONUS_OBJS  = $(addprefix $(OBJ_DIR)/, $(BONUS_SRCS:.c=.o))

# Standard-Regel zum Kompilieren (Mandatory)
all: $(NAME)

# Linken des Programms (Mandatory)
$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -D BUFFER_SIZE=$(BUFFER_SIZE) $(OBJS) -o $(NAME)

# Bonus-Regel zum Kompilieren (überschreibt gnl_test mit den Bonus-Dateien)
bonus: $(BONUS_OBJS)
	$(CC) $(CFLAGS) -D BUFFER_SIZE=$(BUFFER_SIZE) $(BONUS_OBJS) -o $(NAME)

# Kompilieren der einzelnen .c zu .o Dateien im obj/ Ordner
$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -D BUFFER_SIZE=$(BUFFER_SIZE) -c $< -o $@

# Löscht den Ordner mit den Objektdateien (.o)
clean:
	rm -rf $(OBJ_DIR)

# Löscht Objektdateien und das fertige Programm
fclean: clean
	rm -f $(NAME)

# Alles neu bauen
re: fclean all

# Hilfsregel: Ausführen (Baut nicht automatisch neu, nutzt das aktuell kompilierte Programm)
run:
	./$(NAME)

# Hilfsregel: Valgrind (Baut nicht automatisch neu, testet das aktuell kompilierte Programm)
valgrind:
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(NAME)

# Deklariert Regeln, die keine echten Dateien erzeugen
.PHONY: all clean fclean re run valgrind bonus