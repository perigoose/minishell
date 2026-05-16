NAME := minishell

LIBFT_DIR := libft
LIBFT := $(LIBFT_DIR)/libft.a

LDFLAGS := -L$(LIBFT_DIR)
LIBS := -lft -lreadline

CC := cc
CFLAGS := -Wall -Wextra -Werror
INCLUDES := -Iinclude -I$(LIBFT_DIR)/include

# If compiled on macOS, use brew readline instead of libedit
ifeq ($(shell uname),Darwin)
	READLINE_PREFIX := $(shell brew --prefix readline)
	INCLUDES += -I$(READLINE_PREFIX)/include
	LDFLAGS += -L$(READLINE_PREFIX)/lib
endif

ifdef DEBUG
	CFLAGS += -O0 -g3 -fno-omit-frame-pointer
endif

SRC_DIR := src
OBJ_DIR := obj

DIRS :=	ast \
		builtins \
		env \
		errors \
		execute \
		expansion \
		free \
		heredoc \
		lexer \
		repl \
		signals \
		syntax \
		wildcards

AST_FILES :=	branches.c \
				leaves.c \
				redirs.c \
				utils.c \
				words.c

BUILTINS_FILES :=	cd.c \
					echo.c \
					env.c \
					exit.c \
					export.c \
					export_print.c \
					pwd.c \
					unset.c

ENV_FILES :=	env_to_envp.c \
				read.c \
				remove.c \
				write.c

ERRORS_FILES :=	cd.c \
				cmd.c \
				errors.c \
				exit.c \
				export.c \
				heredoc.c \
				redirs.c \
				syntax.c

EXECUTE_FILES :=	assigns.c \
					exec_and_or.c \
					exec_builtin.c \
					exec_cmd.c \
					exec_node.c \
					exec_pipe_child.c \
					exec_pipeline.c \
					executor_child.c \
					path_resolve.c \
					redirs.c

EXPANSION_FILES :=	argv.c \
					expander.c \
					redirs.c

FREE_FILES :=	free.c \
				free_cmd.c

HEREDOC_FILES :=	heredoc.c \
					interactive.c \
					non_interactive.c \
					utils.c

LEXER_FILES :=	control_operators.c \
				lexer.c \
				redirs.c \
				segments.c \
				segments_quotes.c \
				token_utils.c \
				words.c

REPL_FILES :=	process_line.c \
				prompt.c \
				read_line.c \
				repl.c \
				shell_init.c

SIGNALS_FILES :=	actions.c \
					child.c \
					parent.c

SYNTAX_FILES :=	syntax.c

WILDCARDS_FILES :=	collect.c \
					dir.c \
					expansion.c \
					match.c \
					quotes.c

SRCS :=	$(SRC_DIR)/main.c \
		$(addprefix $(SRC_DIR)/ast/, $(AST_FILES)) \
		$(addprefix $(SRC_DIR)/builtins/, $(BUILTINS_FILES)) \
		$(addprefix $(SRC_DIR)/env/, $(ENV_FILES)) \
		$(addprefix $(SRC_DIR)/errors/, $(ERRORS_FILES)) \
		$(addprefix $(SRC_DIR)/execute/, $(EXECUTE_FILES)) \
		$(addprefix $(SRC_DIR)/expansion/, $(EXPANSION_FILES)) \
		$(addprefix $(SRC_DIR)/free/, $(FREE_FILES)) \
		$(addprefix $(SRC_DIR)/heredoc/, $(HEREDOC_FILES)) \
		$(addprefix $(SRC_DIR)/lexer/, $(LEXER_FILES)) \
		$(addprefix $(SRC_DIR)/repl/, $(REPL_FILES)) \
		$(addprefix $(SRC_DIR)/signals/, $(SIGNALS_FILES)) \
		$(addprefix $(SRC_DIR)/syntax/, $(SYNTAX_FILES)) \
		$(addprefix $(SRC_DIR)/wildcards/, $(WILDCARDS_FILES))

OBJS := $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:%.o=%.d)

TESTER_DIR := tester
TESTER_REPO := git@github.com:lucas-russier1/mish_tester

all: $(NAME)

bonus: all

$(NAME): $(LIBFT) $(OBJS)
	@printf "\033[1;32m[LINKING] Build %s binary\033[m\n" "$@"
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) $(LIBS) -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -MMD -MP -c $< -o $@

$(LIBFT): FORCE
	@printf "\033[1;33mMake libft\033[m\n"
	$(MAKE) -C $(LIBFT_DIR) --silent $(if $(DEBUG),DEBUG=1)

FORCE:

debug:
	@printf "\033[1;7;36m-> [DEBUG MODE] <-\033[m\n"
	$(MAKE) DEBUG=1

clean:
	@printf "\033[1;31mclean\033[m\n"
	$(RM) -r $(OBJ_DIR)
	@printf "\033[1;33mclean libft\033[m\n"
	$(MAKE) -C $(LIBFT_DIR) clean --silent

fclean: clean
	@printf "\033[1;31mfclean\033[m\n"
	$(RM) -r $(NAME)
	@printf "\033[1;33mfclean libft\033[m\n"
	$(MAKE) -C $(LIBFT_DIR) fclean --silent

re: fclean all

redebug: fclean debug

clone_tester:
	@git clone $(TESTER_REPO) $(TESTER_DIR)

test:
	./tester/aa_tester.sh

fclean_tester:
	$(RM) -r tester

-include $(DEPS)

.PHONY:	FORCE all bonus debug clean fclean re redebug clone_tester test fclean_tester
