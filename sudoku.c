#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>


typedef struct {
    int taille;
    int taille_sqrt;
} grille_hidden;



int** grille_create(int taille_sqrt) {
    int taille = taille_sqrt * taille_sqrt;

    grille_hidden* gh = malloc(sizeof(grille_hidden) + taille * sizeof(int*));

    gh->taille = taille;
    gh->taille_sqrt = taille_sqrt;

    int** arr = (int**) (gh + 1);
    int* sous_arr = calloc(taille * taille, sizeof(int));
    for (int i = 0; i < taille; i++)
        arr[i] = sous_arr + i * taille;


    return arr;
}

void grille_free(int** arr) {
    free(arr[0]);
    free((grille_hidden*)arr - 1);
}

int grille_taille(int** arr) {
    grille_hidden* gh = (grille_hidden*)arr - 1;
    return gh->taille;
}

int grille_taille_sqrt(int** arr) {
    grille_hidden* gh = (grille_hidden*)arr - 1;
    return gh->taille_sqrt;
}

void grille_print(int** arr) {
    printf("\n");
    for (int i = 0; i < grille_taille(arr); i++) {
        for (int j = 0; j < grille_taille(arr)-1; j++) {
            if (arr[i][j] == 0) printf("   ");
            else printf("%3d", arr[i][j]);
            printf(" | ");
        }
        if (arr[i][grille_taille(arr)-1] != 0) printf("%3d", arr[i][grille_taille(arr)-1]);

        printf("\n");
        // 3n + 3(n-1) = 3(2n-1) = 6n-3
        // +2 pour que ça soit plus joli
        for (int j = 0; j < 6 * grille_taille(arr) - 1; j++) printf("-");
        printf("\n");
    }
    printf("\n");
}


bool case_valide(int** arr, int i, int j) {
    grille_hidden* gh = (grille_hidden*)arr - 1;

    int x = arr[i][j];

    // Une case vide est valide
    if (x == 0) return true;

    // Si la case apparait 2 fois dans une colonne/ligne, on renvoit false
    for (int e = 0; e < grille_taille(arr); e++) {
        if (e != i && arr[e][j] == x) return false;
        if (e != j && arr[i][e] == x) return false;
    }

    // On cherche maintenant un doublon dans le carré autour de la case
    int n = (i / gh->taille_sqrt) * gh->taille_sqrt;
    int p = (j / gh->taille_sqrt) * gh->taille_sqrt;
    
    for (int a = n; a < n + gh->taille_sqrt; a++)
        for (int b = p; b < p + gh->taille_sqrt; b++)
            if (a != i && b != j && arr[a][b] == x)
                return false;

    return true;
}

bool sudoku_valide(int** arr) {
    for (int i = 0; i < grille_taille(arr); i++)
        for (int j = 0; j < grille_taille(arr); j++)
            if (!case_valide(arr, i, j))
                return false;

    return true;
}


bool sudoku_montecarlo_aux(int** arr, int i, int j) {
    grille_hidden* gh = (grille_hidden*)arr - 1;

    // Tant que la colonne est trop grande, on passe à la ligne suivante
    while (i >= gh->taille) {
        i-=gh->taille;
        j++;
    }
    
    // On skip toutes les cases déjà remplies
    while (i < gh->taille && j < gh->taille && arr[i][j] != 0) {
        i++;
        if (i >= gh->taille) {
            i = 0;
            j++;
        }
    }
    
    // Si on est arrivé à la fin du sudoku, on sort
    if (j >= gh->taille) {
        return true;
    }
    
    for (int k = 0; k < 1; k++) {
        arr[i][j] = 1 + random() % gh->taille;

        if (case_valide(arr, i, j) && sudoku_montecarlo_aux(arr, i+1, j))
            return true;

        arr[i][j] = 0;
    }

    return false;
}


bool solve_sudoku_aux(int** arr, int i, int j) {
    // On tente un Monte-Carlo à chaque étape
    if (sudoku_montecarlo_aux(arr, i, j)) return true;

    grille_hidden* gh = (grille_hidden*)arr - 1;

    // Tant que la colonne est trop grande, on passe à la ligne suivante
    while (i >= gh->taille) {
        i-=gh->taille;
        j++;
    }
    
    // On skip toutes les cases déjà remplies
    while (i < gh->taille && j < gh->taille && arr[i][j] != 0) {
        i++;
        if (i >= gh->taille) {
            i = 0;
            j++;
        }
    }
    
    // Si on est arrivé à la fin du sudoku, on sort
    if (j >= gh->taille) {
        return true;
    }

    // On teste tous les numéros possible de 1 à (gh->taille)
    for (int x = 1; x <= gh->taille; x++) {
        arr[i][j] = x;

        if (!case_valide(arr, i, j)) {
            continue;
        }

        // Si un appel récursif fonctionne dans la boucle, on sort
        if (solve_sudoku_aux(arr, i+1, j))
            return true;
    }


    // On a réussi à mettre aucune case, on retourne false
    arr[i][j] = 0;
    return false;
}


bool solve_sudoku(int** arr) {
    return solve_sudoku_aux(arr, 0, 0);
}


int** read_grille(int taille_sqrt) {
    int** grille = grille_create(taille_sqrt);
    int taille = taille_sqrt * taille_sqrt;

    for (int i = 0; i < taille; i++) {
        for (int j = 0; j < taille; j++) {
            scanf("%d ", &grille[i][j]);
        }
    }

    return grille;
}


int main(int argc, char* argv[]) {
    srand(time(NULL));

    if (argc != 2 && argc != 3) {
        printf("Nombre d'arguments incorrect : ../sudoku {taille_sqrt = 3} [pretty_print = y]\n");
        return 1;
    }
    int taille_sqrt = atoi(argv[1]);

    bool pretty_print = argc == 3 && strlen(argv[2]) == 1 && argv[2][0] == 'y';

    int** grille = read_grille(taille_sqrt);
    solve_sudoku(grille);

    
    if (pretty_print)
        grille_print(grille);
    else {
        for (int i = 0; i < taille_sqrt * taille_sqrt * taille_sqrt * taille_sqrt; i++)
            printf("%d ", grille[0][i]);
        printf("\n");
    }

    grille_free(grille);
}