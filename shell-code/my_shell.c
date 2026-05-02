#include  <stdio.h>
#include  <sys/types.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_TOKEN_SIZE 64
#define MAX_NUM_TOKENS 64

/* Splits the string by space and returns the array of tokens
*
*/
char **tokenize(char *line)
{
  char **tokens = (char **)malloc(MAX_NUM_TOKENS * sizeof(char *));
  char *token = (char *)malloc(MAX_TOKEN_SIZE * sizeof(char));
  int i, tokenIndex = 0, tokenNo = 0;

  for(i =0; i < strlen(line); i++){

    char readChar = line[i];

    if (readChar == ' ' || readChar == '\n' || readChar == '\t'){
      token[tokenIndex] = '\0';
      if (tokenIndex != 0){
	tokens[tokenNo] = (char*)malloc(MAX_TOKEN_SIZE*sizeof(char));
	strcpy(tokens[tokenNo++], token);
	tokenIndex = 0; 
      }
    } else {
      token[tokenIndex++] = readChar;
    }
  }
 
  free(token);
  tokens[tokenNo] = NULL ;
  return tokens;
}

void child(char **tokens) {
	pid_t pid = fork();
	
	if (pid < 0) {
		printf("Fork failed\n");
	}
	else if (pid > 0) {
		int status;
		printf("Waiting for the command to finish\n");
		waitpid(pid, &status, 0);
		if (WIFEXITED(status)) {
			printf("Child exit code: %d\n", WEXITSTATUS(status));
		} else if (WIFSIGNALED(status)) {
			printf("Child terminated by signal: %d\n", WTERMSIG(status));
		}
	}
	else {
		printf("Executing the command  %s\n", tokens[0]);
		execvp(tokens[0], tokens);
		perror("execvp");
		printf("Command execeution failed\n");
		exit(1);
	}
}


int main(int argc, char* argv[]) {
	char  line[MAX_INPUT_SIZE];            
	char  **tokens;              
	int i;


	while(1) {			
		/* BEGIN: TAKING INPUT */
		bzero(line, sizeof(line));
		printf("[%d] ", getpid());
		char cwd[1024];
		char *pwd = getcwd(cwd, sizeof(cwd));
		if (pwd != NULL) {
			printf("%s $ ", pwd);
		} else {
			printf("$ ");
		}
		scanf("%[^\n]", line);
		getchar();

		printf("Command entered: %s (remove this debug output later)\n", line);
		/* END: TAKING INPUT */

		line[strlen(line)] = '\n'; //terminate with new line
		tokens = tokenize(line);

		if (strcmp(tokens[0], "cd") == 0) {
			char *target = tokens[1];
			if (target == NULL) {
				target = getenv("HOME");
			}
			if (target == NULL) {
				printf("cd: HOME not set\n");
			} else if (chdir(target) != 0) {
				perror("cd");
			}
		} else {
			child(tokens);
		}
   
       	//do whatever you want with the commands, here we just print them
		
		for(i=0;tokens[i]!=NULL;i++){
			printf("found token %s (remove this debug output later)\n", tokens[i]);
		}
       
		// Freeing the allocated memory	
		for(i=0;tokens[i]!=NULL;i++){
			free(tokens[i]);
		}
		free(tokens);

	}
	return 0;
}
