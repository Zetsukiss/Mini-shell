//---------------------------------------------------------------
//  DEFINE
//---------------------------------------------------------------
#ifndef SHELL_H
#define SHELL_H
//---------------------------------------------------------------
//  INCLUDE
//---------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <locale.h>
#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <sys/types.h>
#ifdef HAVE_SYS_FILE_H
#  include <sys/file.h>
#endif
#include <sys/stat.h>
#include <fcntl.h>

//---------------------------------------------------------------
//  STRUCTURE
//---------------------------------------------------------------


#define MAX_CHAR 100
#define MAX_ARGS 10

typedef struct chain
{
    char command[MAX_CHAR];
    struct chain *next;
} chain;

typedef struct {
  char *name;			// nom de la fonction
  char *doc;			// explication
} COMMAND;

extern char *xmalloc PARAMS((size_t));

extern COMMAND commands[];

//---------------------------------------------------------------
//  PROTOTYPE
//---------------------------------------------------------------


void lireCommande(char *buffer);
//void parserCommande(char *buffer, char **arguments);
void parserCommande(char *buffer, char **arguments, char* tronk);
void executerCommande(char **arguments);
int executerCommandeInterne(char **arguments);
void history(chain *hist, char *buffer);
void printHistoryAsText(chain *hist_head);
void printHistoryAsFile(chain *hist_head, char **arguments);
void gererRedirection(char **arguments);
int check_pipe(char **arguments);
void parserCommandePipe(char **arguments, chain *commands, int nb_pipe);
void adaptCommandePipe(chain *commands, int nb_pipe);
void eraseTestFiles(int nb_pipe);
void varEnv(char *arguments);
void initialize_readline ();


#endif