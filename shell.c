//---------------------------------------------------------------
// structure
//---------------------------------------------------------------

#include "shell.h"

COMMAND commands[] = {//il s'agit des commandes les plus connues
    {"cd","change pour le répertoire"},
    {"ls", "Liste les fichiers et répertoires dans un répertoire"},
    {"pwd", "Affiche le chemin du répertoire courant"},
    {"exit","quitter le shell"},
    {"cp", "Copie des fichiers ou des répertoires"},
    {"mv", "Déplace ou renomme des fichiers ou répertoires"},
    {"rm", "Supprime des fichiers ou des répertoires"},
    {"mkdir", "Crée un répertoire"},
    {"rmdir", "Supprime un répertoire vide"},
    {"touch", "Crée un fichier vide ou met à jour la date de modification d'un fichier"},
    {"echo", "Affiche un message dans la sortie standard"},
    {"cat", "Affiche le contenu d'un fichier"},
    {"more", "Affiche le contenu d'un fichier page par page"},
    {"less", "Affiche le contenu d'un fichier avec navigation interactive"},
    {"man", "Affiche la page de manuel d'une commande"},
    {"chmod", "Modifie les permissions d'un fichier ou répertoire"},
    {"chown", "Change le propriétaire et/ou le groupe d'un fichier ou répertoire"},
    {"find", "Recherche des fichiers dans un répertoire hiérarchique"},
    {"grep", "Recherche une chaîne dans un fichier ou une entrée"},
    {"ps", "Affiche les processus en cours d'exécution"},
    {"top", "Affiche les processus système en temps réel"},
    {(char *)NULL,(char *)NULL}
};
//---------------------------------------------------------------
// DEFINE
//---------------------------------------------------------------

//---------------------------------------------------------------
// PROTOTYPE
//---------------------------------------------------------------

//readline
char *
dupstr (s)
     char *s;
{
  char *r;

  r = xmalloc (strlen (s) + 1);
  strcpy (r, s);
  return (r);
}

char *command_generator PARAMS((const char *, int));
char **fileman_completion PARAMS((const char *, int, int));

void initialize_readline ()
{
  /* Allow conditional parsing of the ~/.inputrc file. */
  rl_readline_name = "shell";

  /* Tell the completer that we want a crack first. */
  rl_attempted_completion_function = fileman_completion;
}

char **
fileman_completion (text, start, end)
     const char *text;
     int start, end;
{
  char **matches;

  matches = (char **)NULL;

  if (start == 0)
    matches = rl_completion_matches (text, command_generator);

  return (matches);
}

char *
command_generator (text, state)
     const char *text;
     int state;
{
  static int list_index, len;
  char *name;


  if (!state)
    {
      list_index = 0;
      len = strlen (text);
    }

  /* Return the next name which partially matches from the command list. */
  while (name = commands[list_index].name)
    {
      list_index++;

      if (strncmp (name, text, len) == 0)
        return (dupstr(name));
    }

  /* If no names matched, then return NULL. */
  return ((char *)NULL);
}
//readline

void lireCommande(char *buffer)
{
    fgets(buffer, MAX_CHAR, stdin);
}

void parserCommande(char *buffer, char **arguments,char* tronk) {
    int i = 0;
    arguments[i] = strtok(buffer, tronk);
    while (arguments[i] != NULL) {
        i++;
        arguments[i] = strtok(NULL, tronk);
    }
    arguments[i] = NULL;
}

int check_pipe(char **arguments)
{
    int count=0;
    int i=0;
    while(arguments[i] != NULL){
        if(strcmp(arguments[i],"|") == 0) count++;
        i++;
    }
    return count;
}

void executerCommande(char **arguments)
{
    int status;
    pid_t pid;
    int background = 0;
    int i = 0;

    // 1. Parcourir les arguments pour vérifier la présence du '&'
    while (arguments[i] != NULL)
    {
        i++;
    }

    if (i > 0 && strcmp(arguments[i - 1], "&") == 0)
    {
        background = 1;          // Indiquer que la commande doit être exécutée en arrière-plan
        arguments[i - 1] = NULL; // Supprimer le '&' des arguments pour ne pas l'exécuter
    }

    // 2. Créer un processus enfant avec fork()
    pid = fork();
    if (pid < 0)
    {
        perror("fork failed");
        exit(1);
    }
    else if (pid == 0)
    {
        // Processus enfant : exécuter la commande
        gererRedirection(arguments);
        execvp(arguments[0], arguments);
        fprintf(stderr, "command failed\n");
        exit(1);
    }
    else
    {
        // Processus parent : déterminer si on attend ou non
        if (!background)
        {
            // Commande en avant-plan : attendre la fin du processus
            waitpid(pid, &status, 0);
        }
        else
        {
            // Commande en arrière-plan : ne pas attendre
            printf("Commande exécutée en arrière-plan avec PID: %d\n", pid);
        }
    }
}

int executerCommandeInterne(char **arguments)
{
    if (strcmp(arguments[0], "cd") == 0)
    {
        chdir(arguments[1]);
        return 1;
    }
    if (strcmp(arguments[0], "exit") == 0)
    {
        exit(0);
        return 1;
    }
    return 0;
}

void history(chain *hist, char *buffer)
{
    strncpy(hist->command, buffer, MAX_CHAR - 1);
    hist->command[MAX_CHAR - 1] = '\n';
    hist->next = malloc(sizeof(chain));
    if (hist->next == NULL)
    {
        fprintf(stderr, "mem alloc failed\n");
        exit(EXIT_FAILURE);
    }
    hist = hist->next;
    hist->next = NULL;
}

void printHistoryAsText(chain *hist_head)
{
    while (hist_head->next != NULL)
    {
        printf("%s", hist_head->command);
        hist_head = hist_head->next;
    }
    printf("\n");
}

void printHistoryAsFile(chain *hist_head, char **arguments)
{
    FILE *file;
    file = fopen("history.txt", "w");
    if (file == NULL)
    {
        printf("Cannot open file %s\n", "history.txt");
        exit(0);
    }
    while (hist_head->next != NULL)
    {
        fprintf(file, "%s\n", hist_head->command);
        hist_head = hist_head->next;
    }
    fclose(file);
    arguments[0] = "less";
    arguments[1] = "history.txt";
    executerCommande(arguments);
    arguments[0] = "rm";
    arguments[1] = "history.txt";
    executerCommande(arguments);
}

void gererRedirection(char **arguments)
{
    FILE *fp;
    for (int i = 0; arguments[i] != NULL; i++)
    {
        if (strcmp(arguments[i], ">") == 0)
        {
            // Output redirection
            if (arguments[i + 1] != NULL)
            {
                fp = freopen(arguments[i + 1], "w", stdout);
                if (fp == NULL)
                {
                    perror("Erreur d'ouverture du fichier pour la redirection de sortie");
                    exit(EXIT_FAILURE);
                }
                arguments[i] = NULL;
            }
        }
        else if (strcmp(arguments[i], "<") == 0)
        {
            // Input redirection
            if (arguments[i + 1] != NULL)
            {
                fp = freopen(arguments[i + 1], "r", stdin);
                if (fp == NULL)
                {
                    perror("Erreur d'ouverture du fichier pour la redirection d'entrée");
                    exit(EXIT_FAILURE);
                }
                arguments[i] = NULL;
            }
        }
    }
    //fclose(fp);
}

void parserCommandePipe(char **arguments, chain *commands, int nb_pipe)
{
    int i,j;
    j=0;
    for(i=0;i<=nb_pipe;i++){
        commands->command[0]='\0';
        while(arguments[j] && strcmp(arguments[j],"|") != 0){
            strcat(commands->command,arguments[j]);
            strcat(commands->command," ");
            j++;
        }
        j++;
        commands->next = malloc(sizeof(chain));
        if(commands->next == NULL){
            fprintf(stderr,"mem alloc failed\n");
            exit(EXIT_FAILURE);
        }
        commands = commands->next;
        commands->next = NULL;
    }
}

void adaptCommandePipe(chain *commands, int nb_pipe){
    strcat(commands->command,"> test1.txt");
    //printf("%s\n",commands->command);
    commands = commands->next;
    for(int i = 1; i<=nb_pipe; i++){
        char newString[MAX_CHAR];
        if(i!=nb_pipe){
            sprintf(newString,"< test%d.txt > test%d.txt",i,i+1);
            strcat(commands->command,newString);
        }
        else{
            sprintf(newString,"< test%d.txt",i);
            strcat(commands->command,newString);
        }
        //printf("%s\n",commands->command);
        commands = commands->next;
    }

}

void eraseTestFiles(int nb_pipe){
    char newString[MAX_CHAR];
    for(int i = 1;i<=nb_pipe; i++){
        sprintf(newString,"rm test%d.txt",i);
        char *args[MAX_ARGS];
        parserCommande(newString,args, " \n");
        executerCommande(args);
    }
}

void varEnv(char *arguments) {
    char *args[MAX_ARGS];
    parserCommande(arguments, args,"=");
    //Création
    if (args[1] != NULL&&getenv(args[0])==NULL) {
        setenv(args[0],args[1],0);
    }
    else {
        setenv(args[0],args[1],1);
    }
}

