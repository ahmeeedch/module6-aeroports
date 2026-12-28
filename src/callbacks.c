/*
 * callbacks.c - les fonctions appelées par les signaux déclarés dans Glade.
 * Un callback ne contient pas de logique : il appelle une fonction du module.
 * À LA FUSION : copier seulement la partie « MODULE » à la fin du callbacks.c commun.
 */
#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <gtk/gtk.h>

#include "callbacks.h"
#include "interface.h"
#include "support.h"
#include "ui_theme.h"
#include "ui_shell.h"
#include "connexion.h"

/* ===================== COMMUN : déjà dans le projet commun ===================== */

gboolean
on_window_connexion_delete_event       (GtkWidget *widget,
                                        GdkEvent *event,
                                        gpointer user_data)
{
  gtk_main_quit ();
  return FALSE;
}

gboolean
on_bascule_theme_button_press_event    (GtkWidget *widget,
                                        GdkEventButton *event,
                                        gpointer user_data)
{
  theme_basculer ();
  return TRUE;
}

void
on_cnx_entry_login_activate            (GtkEntry *entry,
                                        gpointer user_data)
{
  connexion_focus_mdp ();
}

void
on_cnx_entry_mdp_activate              (GtkEntry *entry,
                                        gpointer user_data)
{
  connexion_valider ();
}

void
on_cnx_btnp_connecter_clicked          (GtkButton *button,
                                        gpointer user_data)
{
  connexion_valider ();
}

void
on_cnx_btnf_quitter_clicked            (GtkButton *button,
                                        gpointer user_data)
{
  gtk_main_quit ();
}

void
on_window_admin_destroy                (GtkObject *object,
                                        gpointer user_data)
{
  fenetre_admin_fermer ();
}

gboolean
on_window_admin_key_press_event        (GtkWidget *widget,
                                        GdkEventKey *event,
                                        gpointer user_data)
{
  return fenetre_touche (widget, event);
}

gboolean
on_icone_burger_button_press_event     (GtkWidget *widget,
                                        GdkEventButton *event,
                                        gpointer user_data)
{
  Shell *s = shell_de (widget);
  if (s) shell_menu_basculer (s);
  return TRUE;
}

void
on_btnf_deconnexion_clicked            (GtkButton *button,
                                        gpointer user_data)
{
  /* détruire la fenêtre déclenche on_window_xxx_destroy, qui revient à la connexion */
  gtk_widget_destroy (gtk_widget_get_toplevel (GTK_WIDGET (button)));
}

gboolean
on_nav_button_press_event              (GtkWidget *widget,
                                        GdkEventButton *event,
                                        gpointer user_data)
{
  Shell *s = shell_de (widget);
  int i = GPOINTER_TO_INT (g_object_get_data (G_OBJECT (widget), "index"));
  if (s && i != s->actif) shell_selectionner (s, i, TRUE);
  return TRUE;
}

void
on_window_passager_destroy             (GtkObject *object,
                                        gpointer user_data)
{
  fenetre_espace_fermer ();
}

gboolean
on_window_passager_key_press_event     (GtkWidget *widget,
                                        GdkEventKey *event,
                                        gpointer user_data)
{
  return fenetre_touche (widget, event);
}

/* ===================== MODULE : à copier à la fusion ===================== */

#include "aeroport.h"

void
on_ae_entry_recherche_changed          (GtkEditable *editable,
                                        gpointer user_data)
{
  ae_rechercher ();
}

void
on_ae_combo_filtre_changed             (GtkComboBox *combobox,
                                        gpointer user_data)
{
  ae_rechercher ();
}

void
on_ae_btnp_nouveau_clicked             (GtkButton *button,
                                        gpointer user_data)
{
  ae_nouveau ();
}

void
on_ae_btnf_modifier_clicked            (GtkButton *button,
                                        gpointer user_data)
{
  ae_modifier ();
}

void
on_ae_table_liste_row_activated        (GtkTreeView *treeview,
                                        GtkTreePath *path,
                                        GtkTreeViewColumn *column,
                                        gpointer user_data)
{
  ae_ligne_activee (path);
}

void
on_ae_btnf_reset_clicked               (GtkButton *button,
                                        gpointer user_data)
{
  ae_reinitialiser ();
}

void
on_ae_btnp_enregistrer_clicked         (GtkButton *button,
                                        gpointer user_data)
{
  ae_enregistrer ();
}

void
on_ae_btnf_vider_clicked               (GtkButton *button,
                                        gpointer user_data)
{
  ae_vider ();
}

void
on_ae_btnd_supprimer_clicked           (GtkButton *button,
                                        gpointer user_data)
{
  ae_supprimer ();
}

void
on_ae_table_vols_cursor_changed        (GtkTreeView *treeview,
                                        gpointer user_data)
{
  ae_vol_choisi ();
}

void
on_ae_combo_affect_changed             (GtkComboBox *combobox,
                                        gpointer user_data)
{
  ae_controler_affectation ();
}

void
on_ae_btnp_affecter_clicked            (GtkButton *button,
                                        gpointer user_data)
{
  ae_affecter ();
}

void
on_ae_combo_periode_changed            (GtkComboBox *combobox,
                                        gpointer user_data)
{
  ae_statistiques ();
}

void
on_ae_entry_jour_activate              (GtkEntry *entry,
                                        gpointer user_data)
{
  ae_charge ();
}

void
on_ae_btn_voir_clicked                 (GtkButton *button,
                                        gpointer user_data)
{
  ae_charge ();
}

void
on_ae_entry_e_mot_changed              (GtkEditable *editable,
                                        gpointer user_data)
{
  ae_espace_rechercher ();
}

void
on_ae_table_e_liste_cursor_changed     (GtkTreeView *treeview,
                                        gpointer user_data)
{
  ae_espace_details ();
}
