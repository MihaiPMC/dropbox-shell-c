#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <libgen.h>
#include <errno.h>

#define MAX_LINE 1024
#define MAX_ARGS 64
#define DBXCLI_LOCAL_PATH "./dbxcli"

// Verifică dacă fișierul există local (Cerință Proiect 2)
static int este_fisier_local(const char *cale) {
    return (access(cale, F_OK) == 0);
}

static int se_termina_cu_slash(const char *cale) {
    if (cale == NULL) return 0;
    size_t n = strlen(cale);
    return (n > 0 && cale[n - 1] == '/');
}

// Execută comanda într-un proces copil.
static void executa_proces_dbx(char *const *args) {
    pid_t pid = fork();
    if (pid == 0) {
        if (access(DBXCLI_LOCAL_PATH, X_OK) == 0) {
            execv(DBXCLI_LOCAL_PATH, args);
        } else {
            execvp(args[0], args);
        }
        perror("Eroare la executia dbxcli");
        _exit(EXIT_FAILURE);
    } else if (pid > 0) {
        waitpid(pid, NULL, 0);
    } else {
        perror("Eroare la fork");
    }
}

int main(void) {
    char linie[MAX_LINE];
    char *args[MAX_ARGS];
    char *token;

    printf("====================================================\n");
    printf("  Dropbox Shell - Proiect SO                        \n");
    printf("  Comenzi: ls, mkdir, rm, mv, cp, exit              \n");
    printf("====================================================\n");

    while (1) {
        printf("dbx_shell> ");
        fflush(stdout);

        if (!fgets(linie, sizeof(linie), stdin)) break;
        linie[strcspn(linie, "\n")] = 0;
        if (strlen(linie) == 0) continue;

        int i = 0;
        args[i++] = "dbxcli";

        token = strtok(linie, " \t");
        if (token == NULL) continue;

        if (strcmp(token, "exit") == 0) {
            printf("Iesire din program...\n");
            break;
        }

        // logica pentru comanda 'cp' upload vs download
        if (strcmp(token, "cp") == 0) {
            char *sursa = strtok(NULL, " \t");
            char *destinatie = strtok(NULL, " \t");

            if (!sursa || !destinatie) {
                printf("Utilizare: cp <sursa> <destinatie>\n");
                continue;
            }

            if (sursa[0] == '/') {
                printf("[LOG] Download fortat (cale cloud)\n");
                args[i++] = "get";
                args[i++] = sursa;
                args[i++] = destinatie;
            } else if (este_fisier_local(sursa)) {
                printf("[LOG] Upload detectat (cale locala)\n");
                args[i++] = "put";

                static char cale_finala[MAX_LINE];
                if (se_termina_cu_slash(destinatie)) {
                    const char *nume = basename(sursa);
                    snprintf(cale_finala, sizeof(cale_finala), "%s%s", destinatie, nume);
                    args[i++] = sursa;
                    args[i++] = cale_finala;
                } else {
                    args[i++] = sursa;
                    args[i++] = destinatie;
                }
            } else {
                printf("[LOG] Download detectat (nu exista local)\n");
                args[i++] = "get";
                args[i++] = sursa;
                args[i++] = destinatie;
            }
        }
        // pt restul comenzilor le dam direct pass 
        else if (strcmp(token, "ls") == 0 || strcmp(token, "mkdir") == 0 ||
                 strcmp(token, "rm") == 0 || strcmp(token, "mv") == 0 ||
                 strcmp(token, "du") == 0 || strcmp(token, "account") == 0) {
            
            args[i++] = token;
            while ((token = strtok(NULL, " \t")) != NULL) {
                args[i++] = token;
            }
        } else {
            printf("Comanda necunoscuta: %s\n", token);
            continue;
        }

        args[i] = NULL; 
        executa_proces_dbx(args);
    }
    return 0;
}
