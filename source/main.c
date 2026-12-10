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

static void draw_ui(void) {
    consoleClear();
    printf("\x1b[1;1HMultiSave-3DS - Prototype V1\n");
    printf("--------------------------------\n\n");
    printf("Choisis un emplacement :\n\n");

    for (int i = 0; i < 3; i++) {
        printf("%s %s  [%s]\n",
               (i == selected_slot) ? ">" : " ",
               slots[i].name,
               slots[i].occupied ? "Donnees detectees" : "Vide");
    }

    printf("\n--------------------------------\n");
    printf("Gauche/Droite : choisir un emplacement\n");
    printf("A : Sauvegarder sous... (prototype)\n");
    printf("Y : Charger depuis... (prototype)\n");
    printf("START : quitter\n\n");
    printf("SECURITE : aucune sauvegarde de jeu n'est\n");
    printf("lue, remplacee ou modifiee dans cette version.\n");
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    gfxInitDefault();
    consoleInit(GFX_TOP, NULL);

    while (aptMainLoop()) {
        hidScanInput();
        const u32 keys = hidKeysDown();

        if (keys & KEY_START) break;
        if (keys & KEY_LEFT) selected_slot = (selected_slot + 2) % 3;
        if (keys & KEY_RIGHT) selected_slot = (selected_slot + 1) % 3;

        // Save/restore actions remain disabled until a safe backend is validated.
        draw_ui();
        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }

    gfxExit();
    return 0;
}
