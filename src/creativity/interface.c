#include <stdio.h>
#include "interface.h"
#include <unistd.h>

void set_color(Color c) {
    switch (c) {
        case COLOR_YELLOW:        printf("\033[33m"); break;
        case COLOR_BLUE:          printf("\033[34m"); break;
        case COLOR_BRIGHT_YELLOW: printf("\033[93m"); break;
        case COLOR_BRIGHT_BLUE:   printf("\033[94m"); break;
        case COLOR_WHITE:         printf("\033[97m"); break;
        case COLOR_GRAY:          printf("\033[90m"); break;
        default:                  printf("\033[39m"); break;
    }
}

void reset_color() {
    printf("\033[39m");
}

void set_style(TextStyle s) {
    printf("\033[%dm", s);
}

void reset_style() {
    printf("\033[0m");
}

void clear_screen() {
    printf("\033[H\033[2J\033[3J");
    fflush(stdout);
}


void theme_groddit_title(void) {
    set_color(COLOR_BRIGHT_YELLOW);
    set_style(STYLE_BOLD);
    printf("                       _  .-')               _ .-') _  _ .-') _            .-') _  \n");
    printf("                   ( \\( -O )             ( (  OO) )( (  OO) )          (  OO) )     \n");
    printf("          ,----.    ,------.  .-'),-----. \\     .'_ \\     .'_   ,-.-') /     '._    \n");
    printf("         '  .-./-') |   /`. '( OO'  .-.  ',`'--..._),`'--..._)  |  |OO)|'--...__)   \n");
    printf("         |  |_( O- )|  /  | |/   |  | |  ||  |  \\  '|  |  \\  '  |  |  \\'--.  .--'   \n");
    printf("         |  | .--, \\|  |_.' |\\_) |  |\\|  ||  |   ' ||  |   ' |  |  |(_/   |  |      \n");
    printf("        (|  | '. (_/|  .  '.'  \\ |  | |  ||  |   / :|  |   / : ,|  |_.'   |  |      \n");
    printf("         |  '--'  | |  |\\  \\    `'  '-'  '|  '--'  /|  '--'  /(_|  |      |  |      \n");
    printf("          `------'  `--' '--'     `-----' `-------' `-------'   `--'      `--'      \n");

    reset_style();
    reset_color();
}

void theme_minion_ascii(){
    set_color(COLOR_BRIGHT_YELLOW);
    set_style(STYLE_BOLD);
    printf("                                                                                                    \n");
    printf("                                                 . .,                                               \n");
    printf("                                                  #                                                 \n");
    printf("                                             .*(,,..//,.                                            \n");
    printf("                                             / *( */.( .*                                           \n");
    printf("                       %%&*/*               .*/ .,/&/,**/#                                          \n");
    printf("                 .,., %%///# ,,       /      ,,,,,***/(((/                                          \n");
    printf("                 ,,, #. ##  ,(&%%   &&%%@%%    ,,,,,,,,**///                                        \n");
    printf("                ,#&&( * ,. .*(/*.  ,%%/*,   ,,,,.,,,,**//     @&&(  /   ,* /%%/,,                   \n");
    printf("         #,     %%*,,,*/**/%%(////*  */    ,, ,,,,,,,,,*(*(   ,/&%%@ ... /*... #  ./*    %% #&      \n");
    printf("       *@%%&      ,,,,,,,,,*******((/       ,/,,,*%%@#(,**##(*    *,,*/**(%%*,*,*.(#%%*   &&&.      \n");
    printf("          .%%**,. /,,,,,,,,@@,***/#(         ,/,,,,,,,**#/       ./(,,*/*,,**//(///, ,*             \n");
    printf("                .*,/,,,,,,,,**((#/.         ,,*/****//(((        *,/,,&&&@@@&**(#%%//               \n");
    printf("                  ,,,((//(((((((//          ,,/(/(((#(#((         ,*#((((((((%%(///,                \n");
    printf("                  *,,/*/(///(#(((#(        /**////(((((##(        ,*((////((((**//#                 \n");
    printf("                  //(////((/(((###         /*(///(/((((#(,        ((/((((((((/(#(#                  \n");
    printf("                      (#######%%                #&%%%%%%&#              (#######%%&.                \n");
    printf("                     ./&@(/@&%%/.              *@@@/@@@//,           /((&&&(/&%%/                   \n");
    printf("                                                                                                    \n");
    printf("                                                                                                    \n");     
    reset_style();
    reset_color();
}

void theme_intro_sequence(void) {
    clear_screen();
    theme_groddit_title();
    usleep(1200000); 

    clear_screen();
    theme_minion_ascii();
    usleep(800000);   

    printf("\n");
    theme_banana_loading("Starting Groddit", 40); 
    clear_screen();
}


void theme_print_prompt_prefix(void) {
    set_style(STYLE_BOLD);
    set_color(COLOR_BRIGHT_BLUE);
    printf("minion");
    reset_style();

    set_color(COLOR_BRIGHT_YELLOW);
    printf("@groddit");
    reset_color();

    printf(" >> ");
}

void theme_print_section(const char *title) {
    set_color(COLOR_BRIGHT_BLUE);
    printf("┌──────────────────────────────────────────────┐\n");
    reset_color();

    set_color(COLOR_BRIGHT_YELLOW);
    set_style(STYLE_BOLD);
    printf("│ %-44s │\n", title);
    reset_style();
    reset_color();

    set_color(COLOR_BRIGHT_BLUE);
    printf("└──────────────────────────────────────────────┘\n");
    reset_color();
}

void theme_print_success(const char *msg) {
    set_color(COLOR_BRIGHT_YELLOW);
    set_style(STYLE_BOLD);
    printf("[YEAY] ");
    reset_style();
    reset_color();
    printf("%s\n", msg);
}

void theme_print_error(const char *msg) {
    set_color(COLOR_BLUE);
    set_style(STYLE_BOLD);
    printf("[OOPS] ");
    reset_style();
    reset_color();

    set_color(COLOR_BRIGHT_YELLOW);
    printf("%s\n", msg);
    reset_color();
}

void theme_print_info(const char *msg) {
    set_color(COLOR_GRAY);
    printf("[INFO] %s\n", msg);
    reset_color();
}


void theme_banana_loading(const char *msg, int steps) {
    const char *frames[] = { "🍌   ", " 🍌  ", "  🍌 ", "   🍌" };
    int n = 4;

    for (int i = 0; i < steps; i++) {
        printf("\r");
        set_color(COLOR_BRIGHT_YELLOW);
        printf("%s ", msg);          
        reset_color();

        set_color(COLOR_BRIGHT_YELLOW);
        printf("%s", frames[i % n]); 
        reset_color();

        fflush(stdout);
        usleep(120000);             
    }

    printf("\r");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("%s ... selesai!\n", msg);
    reset_color();
}