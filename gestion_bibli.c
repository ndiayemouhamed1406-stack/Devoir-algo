#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Livre {
    int id;
    char titre[50];
    int annee;
    struct Livre *suivant;
} Livre;

typedef struct Liste {
    Livre *premier;
    int nb_livres;
} Liste;

//  liste vide
Liste *initialisation(){
    Liste *l = malloc(sizeof(Liste));
    l->premier = NULL;
    l->nb_livres = 0;
    return l;
}

// Ajout en tête
void ajoutTete(Liste *l, int id, char *titre, int annee){
    Livre *nouveau = malloc(sizeof(Livre));
    nouveau->id = id;
    strcpy(nouveau->titre, titre);
    nouveau->annee = annee;
    nouveau->suivant = l->premier;
    l->premier = nouveau;
    l->nb_livres++;
}

// Ajout en fin
void insererEnFin(Liste *l, int id, char *titre, int annee){
    Livre *nouveau = malloc(sizeof(Livre));
    nouveau->id = id;
    strcpy(nouveau->titre, titre);
    nouveau->annee = annee;
    nouveau->suivant = NULL;

    if(l->premier == NULL){
        l->premier = nouveau;
    } else {
        Livre *tmp = l->premier;
        while(tmp->suivant != NULL){
            tmp = tmp->suivant;
        }
        tmp->suivant = nouveau;
    }
    l->nb_livres++;
}

// Suppression par identifiant
void supprimer(Liste *liste, int id){
    if(liste->premier == NULL) return; // liste vide

    Livre *p = liste->premier;

    if(p->id == id){
        liste->premier = p->suivant;
        free(p);
        liste->nb_livres--;
    } else {
        Livre *temp = liste->premier;
        while(temp->suivant != NULL && temp->suivant->id != id){
            temp = temp->suivant;
        }
        if(temp->suivant != NULL){
            Livre *p = temp->suivant;
            temp->suivant = p->suivant;
            free(p);
            liste->nb_livres--;
        }
    }
}

// Affichage de la liste
void afficher(Liste *liste){
    if(liste->premier == NULL){
        printf("Liste vide\n");
        return;
    }

    Livre *p = liste->premier;
    printf("\n--- Liste des livres ---\n");
    while(p != NULL){
        printf("ID=%d | %s | %d\n", p->id, p->titre, p->annee);
        p = p->suivant;
    }
    printf("Total : %d livres\n", liste->nb_livres);
}

// Programme principal
int main(){
    Liste *l = initialisation();

    
    ajoutTete(l, 1, "Livre PYTHON", 1862);
    insererEnFin(l, 2, "Livre LARAVEL", 1943);
    insererEnFin(l, 3, "Livre JAVA", 1988);
    ajoutTete(l, 4, "Livre PROBA", 1885);

    printf("Avant suppression :\n");
    afficher(l);

    
    printf("\nSuppression du livre avec ID 3...\n");
    supprimer(l, 3);

    afficher(l);

    return 0;
}
