#include <gtk/gtk.h>


gboolean
on_window_connexion_delete_event       (GtkWidget *widget,
                                        GdkEvent *event,
                                        gpointer user_data);

gboolean
on_bascule_theme_button_press_event    (GtkWidget *widget,
                                        GdkEventButton *event,
                                        gpointer user_data);

void
on_cnx_entry_login_activate            (GtkEntry *entry,
                                        gpointer user_data);

void
on_cnx_entry_mdp_activate              (GtkEntry *entry,
                                        gpointer user_data);

void
on_cnx_btnp_connecter_clicked          (GtkButton *button,
                                        gpointer user_data);

void
on_cnx_btnf_quitter_clicked            (GtkButton *button,
                                        gpointer user_data);

void
on_window_admin_destroy                (GtkObject *object,
                                        gpointer user_data);

gboolean
on_window_admin_key_press_event        (GtkWidget *widget,
                                        GdkEventKey *event,
                                        gpointer user_data);

gboolean
on_icone_burger_button_press_event     (GtkWidget *widget,
                                        GdkEventButton *event,
                                        gpointer user_data);

void
on_btnf_deconnexion_clicked            (GtkButton *button,
                                        gpointer user_data);

gboolean
on_nav_button_press_event              (GtkWidget *widget,
                                        GdkEventButton *event,
                                        gpointer user_data);

void
on_ae_entry_recherche_changed          (GtkEditable *editable,
                                        gpointer user_data);

void
on_ae_combo_filtre_changed             (GtkComboBox *combobox,
                                        gpointer user_data);

void
on_ae_btnp_nouveau_clicked             (GtkButton *button,
                                        gpointer user_data);

void
on_ae_btnf_modifier_clicked            (GtkButton *button,
                                        gpointer user_data);

void
on_ae_table_liste_row_activated        (GtkTreeView *treeview,
                                        GtkTreePath *path,
                                        GtkTreeViewColumn *column,
                                        gpointer user_data);

void
on_ae_btnf_reset_clicked               (GtkButton *button,
                                        gpointer user_data);

void
on_ae_btnp_enregistrer_clicked         (GtkButton *button,
                                        gpointer user_data);

void
on_ae_btnf_vider_clicked               (GtkButton *button,
                                        gpointer user_data);

void
on_ae_btnd_supprimer_clicked           (GtkButton *button,
                                        gpointer user_data);

void
on_ae_table_vols_cursor_changed        (GtkTreeView *treeview,
                                        gpointer user_data);

void
on_ae_combo_affect_changed             (GtkComboBox *combobox,
                                        gpointer user_data);

void
on_ae_btnp_affecter_clicked            (GtkButton *button,
                                        gpointer user_data);

void
on_ae_combo_periode_changed            (GtkComboBox *combobox,
                                        gpointer user_data);

void
on_ae_entry_jour_activate              (GtkEntry *entry,
                                        gpointer user_data);

void
on_ae_btn_voir_clicked                 (GtkButton *button,
                                        gpointer user_data);

void
on_window_passager_destroy             (GtkObject *object,
                                        gpointer user_data);

gboolean
on_window_passager_key_press_event     (GtkWidget *widget,
                                        GdkEventKey *event,
                                        gpointer user_data);

void
on_ae_entry_e_mot_changed              (GtkEditable *editable,
                                        gpointer user_data);

void
on_ae_table_e_liste_cursor_changed     (GtkTreeView *treeview,
                                        gpointer user_data);
