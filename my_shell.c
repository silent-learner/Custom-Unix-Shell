#define _GNU_SOURCE
#include <stdio.h>
#include <sys/types.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <stdbool.h>
#include <signal.h>
#include <limits.h>
#include <fcntl.h>

#define MAX_INPUT_SIZE 1024
#define MAX_TOKEN_SIZE 64
#define MAX_NUM_TOKENS 64
#define MAX_FOREGROUND 64
#ifndef PATH_MAX
#define PATH_MAX 4096
#endif

/* Splits the string by space and returns the array of tokens
 *
 */
char **tokenize(char *line)
{
	char **tokens = (char **)malloc(MAX_NUM_TOKENS * sizeof(char *));
	char *token = (char *)malloc(MAX_TOKEN_SIZE * sizeof(char));
	int i, tokenIndex = 0, tokenNo = 0;

	for (i = 0; i < strlen(line); i++)
	{

		char readChar = line[i];

		if (readChar == ' ' || readChar == '\n' || readChar == '\t')
		{
			token[tokenIndex] = '\0';
			if (tokenIndex != 0)
			{
				tokens[tokenNo] = (char *)malloc(MAX_TOKEN_SIZE * sizeof(char));
				strcpy(tokens[tokenNo++], token);
				tokenIndex = 0;
			}
		}
		else
		{
			token[tokenIndex++] = readChar;
		}
	}

	free(token);
	tokens[tokenNo] = NULL;
	return tokens;
}

pid_t fore_pid[64];
int num_fore = 0;
bool has_signal = false;

void handle_sigint(int sig)
{
	has_signal = true;
	if (num_fore > 0)
	{
		for(int i = 0; i < num_fore ; i++){
			if(fore_pid[i] == 0) {
				num_fore = 1;
				continue;
			}
			printf("Killing %d.\n",fore_pid[i]);
			kill(fore_pid[i], SIGKILL);
			waitpid(fore_pid[i], NULL, 0);
		}
	}
	else
	{
		printf("\n");
		char cwd[PATH_MAX];
		if (getcwd(cwd, sizeof(cwd)) != NULL)
		{
			printf("~%s$ ", cwd);
			fflush(stdout);
		}
	}
}

int main(int argc, char *argv[])
{
	pid_t pid;
	int num_back = 0;
	int back_pids[64] = {0};
	char line[MAX_INPUT_SIZE];
	char **tokens;
	char ***fore_ground_tokens;
	int i;
	char cwd[PATH_MAX];

	struct sigaction sa_int;
	sa_int.sa_handler = handle_sigint;
	sigemptyset(&sa_int.sa_mask);
	sa_int.sa_flags = SA_RESTART;
	sigaction(SIGINT, &sa_int, NULL);

	while (1)
	{
		/* BEGIN: TAKING INPUT */
		bzero(line, sizeof(line));
		if (getcwd(cwd, PATH_MAX) == NULL)
		{
			printf("Cannot get current working directory\n");
			exit(1);
		}
		printf("~%s$ ", cwd);
		if (scanf("%[^\n]", line) == EOF)
		{
			for (int i = 0; i < num_back; i++)
			{
				kill(back_pids[i], SIGKILL);
				waitpid(back_pids[i], NULL, 0);
			}
			printf("\n");
			exit(0);
		}
		getchar();

		while (1)
		{
			int reaped_pid = waitpid(-1, NULL, WNOHANG);
			if (reaped_pid <= 0)
			{
				break;
			}
			else
			{
				printf("Shell : Background Process %d reaped\n", reaped_pid);
			}
		}

		if (strcmp(line, "") == 0)
		{
			continue;
		}

		/* END: TAKING INPUT */

		line[strlen(line)] = '\n';
		tokens = tokenize(line);

		// checking if command is cd
		if (strcmp(tokens[0], "cd") == 0)
		{
			if (tokens[1] == NULL)
			{
				printf("No arguments passed to cd\n");
			}
			if (chdir(tokens[1]) != 0)
			{
				printf("No such file or directory exists : %s\n", tokens[1]);
			}
			continue;
		}
		// checking if command is exit
		if (strcmp(tokens[0], "exit") == 0)
		{
			for (int i = 0; i < num_back; i++)
			{
				kill(back_pids[i], SIGKILL);
				waitpid(back_pids[i], NULL, 0);
			}
			for (i = 0; tokens[i] != NULL; i++)
			{
				free(tokens[i]);
			}
			free(tokens);
			exit(0);
		}

		bool is_background = false;
		bool is_multiple = false;
		bool serial = false;

		for (int i = 0; tokens[i] != NULL; i++)
		{
			if (strcmp(tokens[i], "&") == 0)
			{
				is_background = true;
				tokens[i] = NULL;
				break;
			}
			if (strcmp(tokens[i], "&&") == 0 || strcmp(tokens[i], "&&&") == 0)
			{
				is_multiple = true;
				if (strcmp(tokens[i], "&&") == 0)
					serial = true;
				num_fore++;
			}
		}

		if (is_multiple)
		{
			/* code */
			num_fore++;

			fore_ground_tokens = malloc(MAX_FOREGROUND * sizeof(char **));
			char **cmd;
			const char *sep = serial ? "&&" : "&&&";
			int it = 0;
			int cmd_num = 0;

			while (tokens[it] != NULL)
			{
				cmd = malloc(MAX_NUM_TOKENS * sizeof(char *));
				int pos = 0;

				while (tokens[it] != NULL && strcmp(tokens[it], sep) != 0)
				{
					cmd[pos++] = strdup(tokens[it]); // make copy
					it++;
				}
				cmd[pos] = NULL;

				fore_ground_tokens[cmd_num++] = cmd;

				if (tokens[it] != NULL)
					it++; // skip sep
			}

			// printf("Total %d commands\n", cmd_num);

			for (int i = 0; i < cmd_num; i++)
			{
				for (int j = 0; fore_ground_tokens[i][j] != NULL; j++)
				{
					printf("%s ", fore_ground_tokens[i][j]);
				}
				printf("\n");
			}

			if(serial){
				for(int i = 0; i < num_fore; i++){
					pid_t f_pid = fork();
					if(f_pid == 0){
						//child
						execvp(fore_ground_tokens[i][0],fore_ground_tokens[i]);
						printf("Exec failed for %d child.\n",i+1);
					}else{
						fore_pid[i] = f_pid;
						waitpid(f_pid,NULL,0);
					}
				}
			}else{
				for(int i = 0; i < num_fore; i++){
					pid_t f_pid = fork();
					if(f_pid == 0){
						//child
						execvp(fore_ground_tokens[i][0],fore_ground_tokens[i]);
						printf("Exec failed for %d child.\n",i+1);
					}else{
						fore_pid[i] = f_pid;
					}
				}
				for(int i= 0; i < num_fore; i++){
					waitpid(fore_pid[i],NULL,0);
				}
			}
			num_fore = 0;
			for(int i = 0; i <  cmd_num; i++){
				for(int j = 0; fore_ground_tokens[i][j] != NULL; j++){
					free(fore_ground_tokens[i][j]);
				}
			}
			free(fore_ground_tokens);
			continue;
		}

		pid = fork();

		if (pid == -1)
		{
			printf("Fork failed\n");
			exit(1);
		}

		if (pid == 0)
		{
			execvp(tokens[0], tokens);
			printf("Exec failed\n");
			exit(1);
		}

		if (!is_background)
		{
			fore_pid[0] = pid;
			waitpid(pid, NULL, 0);
			fore_pid[0] = 0;
			num_fore = 0;
		}
		else
		{
			back_pids[num_back++] = pid;
		}

		for (i = 0; tokens[i] != NULL; i++)
		{
			free(tokens[i]);
		}
		free(tokens);
	}
	return 0;
}
