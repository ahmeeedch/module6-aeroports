#include "aeroport.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    const char *fichier = "aeroports.txt";
    FILE *f = fopen(fichier, "w");
    aeroport a;
    GtkListStore *liste;
    char *valeur;
    GtkTreeIter ligne;
    const char *attendu[] = {
        "21", "ARE", "Ela Airport", "Tunis", "Zone 3", "123", "National", "Ouvert"
    };
    int i;

    assert(f != NULL);
    fputs("21\tARE\tEla Airport\tTunis\tZone 3\t123\tNational\n"
          "22\tTUN\tTunis Carthage\tTunis\tTunisie\t60\tInternational\tOuvert\n"
          "23\tCDG\tCharles de Gaulle\tParis\tFrance\t90\tInternational\tOuvert\n", f);
    assert(fclose(f) == 0);

    a = chercher_aeroport((char *)fichier, 21);
    assert(a.id == 21);
    assert(strcmp(a.pays, "Zone 3") == 0);
    assert(strcmp(a.statut, "Ouvert") == 0);
    assert(chercher_code((char *)fichier, "are").id == 21);

    a = (aeroport){25, 5, "NBE", "Enfidha-Hammamet", "Enfidha",
                   "Tunisie", "International"};
    assert(ajouter_aeroport((char *)fichier, a));
    assert(strcmp(chercher_aeroport((char *)fichier, 25).statut, "Ouvert") == 0);

    a.id = 24;
    a.capacite = 10;
    strcpy(a.code, "tun");
    strcpy(a.nom, "Duplicate IATA");
    strcpy(a.ville, "Tunis");
    strcpy(a.pays, "Tunisie");
    strcpy(a.type, "National");
    strcpy(a.statut, "Ouvert");
    assert(!ajouter_aeroport((char *)fichier, a));

    strcpy(a.code, "ORY");
    f = fopen("aeroports.txt.tmp", "w");
    assert(f != NULL);
    fputs("stale temporary data", f);
    assert(fclose(f) == 0);
    assert(ajouter_aeroport((char *)fichier, a));
    assert(fopen("aeroports.txt.tmp", "r") == NULL);

    liste = gtk_list_store_new(8, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_STRING);
    assert(filtrer_aeroports((char *)fichier, liste, " cdg ", NULL, NULL) == 1);
    assert(gtk_tree_model_get_iter_first(GTK_TREE_MODEL(liste), &ligne));
    gtk_tree_model_get(GTK_TREE_MODEL(liste), &ligne,
                       1, &valeur, -1);
    assert(strcmp(valeur, "CDG") == 0);
    g_free(valeur);

    assert(filtrer_aeroports((char *)fichier, liste, "", NULL, NULL) == 5);
    assert(gtk_tree_model_iter_nth_child(GTK_TREE_MODEL(liste), &ligne, NULL, 0));
    for (i = 0; i < 8; i++)
    {
        gtk_tree_model_get(GTK_TREE_MODEL(liste), &ligne, i, &valeur, -1);
        assert(strcmp(valeur, attendu[i]) == 0);
        g_free(valeur);
    }

    g_object_unref(liste);
    assert(supprimer_aeroport((char *)fichier, 24));
    assert(chercher_code((char *)fichier, "ORY").id == -1);
    assert(chercher_aeroport((char *)fichier, 25).id == 25);
    return 0;
}
