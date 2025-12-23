#include "shell.h"
int main()
{
    setlocale (LC_ALL, "");

    initialize_readline ();
    
    chain *hist_head = malloc(sizeof(chain));

    if (hist_head == NULL)
    {
        fprintf(stderr, "mem alloc failed\n");
        exit(EXIT_FAILURE);
    }
    hist_head->next = NULL;

    while (1)
    {
        char *stdIn = readline("shell>");
        add_history(stdIn);
        char *args[MAX_ARGS];
        chain *hist_tail = hist_head;

        while (hist_tail->next != NULL)
        {
            hist_tail = hist_tail->next;
        }//obtenir le dernier élement de l'historique

        //lireCommande(stdIn); On utilise le readline de la bibliothèque Readline
        history(hist_tail, stdIn);
        parserCommande(stdIn, args," \n");

        // division de la commande en partie de la commande qui est pipe
        int nb_pipe = check_pipe(args); 
        chain *commands = malloc(sizeof(chain));
        if (commands == NULL)
        {
            fprintf(stderr, "mem alloc failed\n");
            exit(EXIT_FAILURE);
        }
        commands->next = NULL;
        chain *head_commands = commands;
        if(nb_pipe==0){
            if (strcmp(args[0], "historyAsText") == 0)
            {
                chain *hist = hist_head;
                printHistoryAsText(hist);
            }
            else if (strcmp(args[0], "historyAsFile") == 0)
            {
                chain *hist = hist_head;
                printHistoryAsFile(hist, args);
            }
            else if(strchr(stdIn, '=') != NULL){
                varEnv(stdIn);
            }
            else if (executerCommandeInterne(args) != 1)
            {
                executerCommande(args);
            }
        }
        else{
            parserCommandePipe(args, commands, nb_pipe);
            commands = head_commands;
            adaptCommandePipe(commands, nb_pipe);
            for(int i = 0; i<=nb_pipe; i++){
                char *argsBis[MAX_ARGS];
                parserCommande(head_commands->command, argsBis," \n");
                executerCommande(argsBis);
                head_commands = head_commands->next; 
            }
            eraseTestFiles(nb_pipe);
        }
    }
}
