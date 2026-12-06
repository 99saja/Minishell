# ✨ Project Settings
NAME        = minishell
CC          = cc
CFLAGS      = -Wall -Wextra -Werror -g3
LIBFT_DIR   = ./libft
LIBFT       = $(LIBFT_DIR)/libft.a
INC_DIR     = ./includes
INCLUDES    = -I $(INC_DIR) -I $(LIBFT_DIR)
RM          = rm -rf

# 🌸 Directories
OBJ_DIR     = obj/

# 🌸 Source Files
SRC_MAIN    = src/main/main.c src/main/main_utils.c \
              src/main/core_init.c \
              src/main/core_signals.c src/main/core_cleanup.c
SRC_PARSE   = src/parsing/ps_main.c src/parsing/ps_lexer.c \
              src/parsing/ps_token_handler.c src/parsing/ps_expander.c \
              src/parsing/ps_quote_trim.c src/parsing/ps_expander_utils.c \
              src/parsing/ps_syntax_check.c src/parsing/ps_list_builder.c \
              src/parsing/ps_list_builder_utils.c src/parsing/ps_list_builder_utils2.c \
              src/parsing/ps_heredoc.c
SRC_EXEC    = src/exec/ex_launcher.c src/exec/ex_child_proc.c \
              src/exec/ex_pipe_manager.c src/exec/ex_path_finder.c \
              src/exec/ex_redirections.c src/exec/ex_heredoc.c \
              src/exec/ex_heredoc_utils.c src/exec/ex_heredoc_quotes.c \
              src/exec/ex_wait_status.c src/exec/ex_heredoc_utils2.c \
              src/exec/ex_utils.c src/exec/ex_pipe_utils.c \
              src/exec/ex_simple_builtin.c src/exec/ex_re_utils.c \
              src/exec/ex_launcher_utils.c src/exec/ex_utils2.c
SRC_BUILT   = src/builtins/bi_dispatcher.c src/builtins/bi_echo.c \
              src/builtins/bi_cd.c src/builtins/bi_pwd.c \
              src/builtins/bi_export.c src/builtins/bi_unset.c \
              src/builtins/bi_env.c src/builtins/bi_exit.c \
              src/builtins/bi_export_utils.c src/builtins/bi_declare.c
SRC_ENV     = src/env/env_manager.c src/env/env_converter.c \
              src/env/env_utils.c
SRC_UTILS   = src/utils/ut_errors.c src/utils/ut_memory.c \
              src/utils/ut_strings.c

SRCS        = $(SRC_MAIN) $(SRC_PARSE) $(SRC_EXEC) \
              $(SRC_BUILT) $(SRC_ENV) $(SRC_UTILS)

OBJS        = $(SRCS:%.c=$(OBJ_DIR)%.o)

# 🎀 Aesthetic Palette
PINK_BABY   = \033[38;2;255;192;203m
PINK_PASTEL = \033[38;2;255;182;193m
PINK_HOT    = \033[38;2;255;105;180m
PINK_DEEP   = \033[38;2;255;20;147m
PINK_MEDIUM = \033[38;2;255;140;170m
RESET       = \033[0m

# 🛠️ Rules
all: $(LIBFT) $(NAME)

$(LIBFT):
	@echo "$(PINK_BABY)🛠️  Compiling Libft...$(RESET)"
	@$(MAKE) -s -C $(LIBFT_DIR)

$(NAME): $(OBJS) $(LIBFT)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -lreadline -o $(NAME)
	@echo "$(PINK_HOT)🌸 $(NAME) is compiled and ready! 🌸$(RESET)"

$(OBJ_DIR)%.o: %.c
	@mkdir -p $(dir $@)
	@echo "$(PINK_BABY)🎀 Compiling:$(RESET) $(PINK_HOT)[✓]$(RESET) $(PINK_PASTEL)$<$(RESET)"
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@$(RM) $(OBJ_DIR)
	@$(MAKE) -s -C $(LIBFT_DIR) clean
	@echo "$(PINK_MEDIUM)🧹 Objects and directory cleaned!$(RESET)"

fclean: clean
	@$(RM) $(NAME)
	@$(MAKE) -s -C $(LIBFT_DIR) fclean
	@echo "$(PINK_DEEP)💥 Everything deleted!$(RESET)"

re: fclean all

.PHONY: all clean fclean re