#include <3ds.h>
#include <stdio.h>

typedef struct {
    const char *name;
    bool occupied;
} SaveSlot;

static SaveSlot slots[3] = {
    {"Emplacement 1", false},
    {"Emplacement 2", false},
    {"Emplacement 3", false}
};

static int selected_slot = 0;
static PrintConsole top_console;
static PrintConsole bottom_console;

static void draw_ui(void) {
    // Ecran superieur : titre et emplacements.
    consoleSelect(&top_console);
    consoleClear();

    printf("\n");
    printf("          MULTISAVE-3DS\n");
    printf("          Prototype V1\n");
    printf("\n");
    printf("  +------------------------------+\n");
    printf("  |      TES EMPLACEMENTS        |\n");
    printf("  +------------------------------+\n");

    for (int i = 0; i < 3; i++) {
        printf("  |                              |\n");
        printf("  | %s %s\n",
               (i == selected_slot) ? ">" : " ",
               slots[i].name);
        printf("  |      Etat : %-16s |\n",
               slots[i].occupied ? "Donnees detectees" : "Vide");
        printf("  |                              |\n");
    }

    printf("  +------------------------------+\n");

    // Ecran inferieur : details et commandes.
    consoleSelect(&bottom_console);
    consoleClear();

    printf("\n");
    printf("          EMPLACEMENT CHOISI\n");
    printf("\n");
    printf("  %s\n", slots[selected_slot].name);
    printf("  Etat : %s\n",
           slots[selected_slot].occupied ? "Donnees detectees" : "Vide");
    printf("\n");
    printf("  COMMANDES\n");
    printf("  Gauche / Droite : choisir\n");
    printf("  A : Sauvegarder sous...\n");
    printf("  Y : Charger depuis...\n");
    printf("  START : quitter\n");
    printf("\n");
    printf("  Les actions A et Y sont encore\n");
    printf("  des fonctions de prototype.\n");
    printf("\n");
    printf("  SECURITE\n");
    printf("  Aucune sauvegarde de jeu n'est\n");
    printf("  lue ou modifiee pour le moment.\n");
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    gfxInitDefault();
    consoleInit(GFX_TOP, &top_console);
    consoleInit(GFX_BOTTOM, &bottom_console);

    while (aptMainLoop()) {
        hidScanInput();
        const u32 keys = hidKeysDown();

        if (keys & KEY_START) break;
        if (keys & KEY_LEFT) selected_slot = (selected_slot + 2) % 3;
        if (keys & KEY_RIGHT) selected_slot = (selected_slot + 1) % 3;

        // Les actions de sauvegarde/restauration restent desactivees.
        draw_ui();
        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }

    gfxExit();
    return 0;
}
