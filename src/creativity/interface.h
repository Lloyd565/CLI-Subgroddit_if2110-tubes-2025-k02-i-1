#ifndef INTERFACE_H
#define INTERFACE_H

typedef enum {
    COLOR_DEFAULT,
    COLOR_YELLOW,
    COLOR_BLUE,
    COLOR_BRIGHT_YELLOW,
    COLOR_BRIGHT_BLUE,
    COLOR_WHITE,
    COLOR_GRAY
} Color;

typedef enum {
    STYLE_RESET   = 0,
    STYLE_BOLD    = 1,
    STYLE_ITALIC  = 3,
    STYLE_UNDERLINE = 4,
    STYLE_BLINK   = 5
} TextStyle;


void set_color(Color c);
void reset_color(void);
void set_style(TextStyle s);
void reset_style(void);
void clear_screen(void);

void theme_minion_ascii(void);
void theme_print_prompt_prefix(void);
void theme_print_section(const char *title);
void theme_groddit_title(void);
void theme_intro_sequence(void);
void theme_print_success(const char *msg);
void theme_print_error(const char *msg);
void theme_print_info(const char *msg);
void theme_banana_loading(const char *msg, int steps);

#endif
