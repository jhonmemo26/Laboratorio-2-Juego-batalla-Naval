#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "stdbool.h"

//--------------------------------------------------//
// PULSADORES
#define BTN_UP      34
#define BTN_DOWN    35
#define BTN_LEFT    36
#define BTN_RIGHT   39
#define BTN_SELECT  32

//--------------------------------------------------//
// FILAS
#define ROW1 2
#define ROW2 22
#define ROW3 4
#define ROW4 16
#define ROW5 17
#define ROW6 5
#define ROW7 18
#define ROW8 21

//--------------------------------------------------//
// COLUMNAS
#define COL_G1 14
#define COL_G2 12
#define COL_G3 13
#define COL_G4 19

#define COL_R1 23  
#define COL_R2 25
#define COL_R3 26
#define COL_R4 27

static int bloqueo_boton = 0;

//--------------------------------------------------//
// ARRAYS

static const int PINES_FILAS[8] = {
    ROW1,ROW2,ROW3,ROW4,ROW5,ROW6,ROW7,ROW8
};

static const int PINES_VERDE[4] = {
    COL_G1,COL_G2,COL_G3,COL_G4
};

static const int PINES_ROJO[4]  = {
    COL_R1,COL_R2,COL_R3,COL_R4
};

//--------------------------------------------------//
// TIPOS

typedef enum { FASE_X, FASE_Y } FaseJuego;

typedef struct {
    int cursor_fila;
    int cursor_columna;
    int objetivos[8][2];
    int total_objetivos;
    FaseJuego fase;
    int intentos;
    int aciertos;
} EstadoJuego;

static EstadoJuego estado = {
    .cursor_fila = 0,
    .cursor_columna = 0,
    .total_objetivos = 0,
    .fase = FASE_X,
    .intentos = 0,
    .aciertos = 0
};

//--------------------------------------------------//
// MATRIZ

void apagar_matriz(void)
{
    for (int i = 0; i < 8; i++)
        gpio_set_level(PINES_FILAS[i], 0);

    for (int i = 0; i < 4; i++)
    {
        gpio_set_level(PINES_VERDE[i], 1);
        gpio_set_level(PINES_ROJO[i],  1);
    }
}

void dibujar_pixel(int fila, int columna)
{
    gpio_set_level(PINES_FILAS[fila], 1);

    if (columna < 4)
        gpio_set_level(PINES_ROJO[columna], 0);
    else
        gpio_set_level(PINES_VERDE[columna - 4], 0);
}

//--------------------------------------------------//
// BOTONES

int boton_presionado(int pin)
{
    return gpio_get_level(pin) == 0;
}

//--------------------------------------------------//
// GPIO INIT

static void gpio_init(void)
{
    gpio_config_t out_cfg = {
        .pin_bit_mask =
            (1ULL<<ROW1)|(1ULL<<ROW2)|(1ULL<<ROW3)|(1ULL<<ROW4)|
            (1ULL<<ROW5)|(1ULL<<ROW6)|(1ULL<<ROW7)|(1ULL<<ROW8)|
            (1ULL<<COL_G1)|(1ULL<<COL_G2)|(1ULL<<COL_G3)|(1ULL<<COL_G4)|
            (1ULL<<COL_R1)|(1ULL<<COL_R2)|(1ULL<<COL_R3)|(1ULL<<COL_R4),
        .mode = GPIO_MODE_OUTPUT
    };
    gpio_config(&out_cfg);

    gpio_config_t in_cfg = {
        .pin_bit_mask =
            (1ULL<<BTN_UP)|(1ULL<<BTN_DOWN)|(1ULL<<BTN_LEFT)|
            (1ULL<<BTN_RIGHT)|(1ULL<<BTN_SELECT),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE
    };
    gpio_config(&in_cfg);
}

//--------------------------------------------------//
// INPUT

static void handle_input(EstadoJuego *e)
{
    if (!boton_presionado(BTN_UP) &&
        !boton_presionado(BTN_DOWN) &&
        !boton_presionado(BTN_LEFT) &&
        !boton_presionado(BTN_RIGHT))
    {
        bloqueo_boton = 0;
    }

    if (bloqueo_boton) return;

    if (boton_presionado(BTN_UP) && e->cursor_fila > 0)
    { e->cursor_fila--; bloqueo_boton = 1; }

    else if (boton_presionado(BTN_DOWN) && e->cursor_fila < 7)
    { e->cursor_fila++; bloqueo_boton = 1; }

    else if (boton_presionado(BTN_RIGHT) && e->cursor_columna < 7)
    { e->cursor_columna++; bloqueo_boton = 1; }

    else if (boton_presionado(BTN_LEFT) && e->cursor_columna > 0)
    { e->cursor_columna--; bloqueo_boton = 1; }
}

//--------------------------------------------------//
// ANIMACIONES

void anim_confirmar(int f,int c)
{
    for(int k=0;k<3;k++){
        for(int i=0;i<40;i++){
            apagar_matriz();
            dibujar_pixel(f,c);
            vTaskDelay(pdMS_TO_TICKS(2));
        }
        apagar_matriz();
        vTaskDelay(pdMS_TO_TICKS(80));
    }
}

int num2[8][8]={
{1,1,1,1,1,1,1,1},
{0,0,0,0,0,0,1,0},
{0,0,0,0,0,1,0,0},
{0,0,0,0,1,0,0,0},
{0,0,0,1,0,0,0,0},
{0,0,1,0,0,0,0,0},
{0,1,0,0,0,0,0,0},
{1,1,1,1,1,1,1,1}
};

void anim_num2()
{
    for(int t=0;t<1000;t++){
        for(int f=0;f<8;f++){
            apagar_matriz();
            for(int c=0;c<8;c++)
                if(num2[f][c]) dibujar_pixel(f,c);
            vTaskDelay(pdMS_TO_TICKS(5));
        }
    }
}

int X[8][8]={
{1,0,0,0,0,0,0,1},
{0,1,0,0,0,0,1,0},
{0,0,1,0,0,1,0,0},
{0,0,0,1,1,0,0,0},
{0,0,0,1,1,0,0,0},
{0,0,1,0,0,1,0,0},
{0,1,0,0,0,0,1,0},
{1,0,0,0,0,0,0,1}
};

void anim_error()
{
    for(int t=0;t<400;t++){
        for(int f=0;f<8;f++){
            apagar_matriz();
            for(int c=0;c<8;c++)
                if(X[f][c]) dibujar_pixel(f,c);
            vTaskDelay(pdMS_TO_TICKS(5));
        }
    }
}

int check[8][8]={
{0,0,0,0,0,0,0,1},
{0,0,0,0,0,0,1,0},
{0,0,0,0,0,1,0,0},
{1,0,0,0,1,0,0,0},
{0,1,0,1,0,0,0,0},
{0,0,1,0,0,0,0,0},
{0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0}
};

void anim_ok()
{
    for(int t=0;t<400;t++){
        for(int f=0;f<8;f++){
            apagar_matriz();
            for(int c=0;c<8;c++)
                if(check[f][c]) dibujar_pixel(f,c);
            vTaskDelay(pdMS_TO_TICKS(5));
        }
    }
}

//--------------------------------------------------//
// NUMEROS para los aciertos 

int numeros[10][8][8] = {
{{0,1,1,1,1,1,1,0},{1,1,0,0,0,0,1,1},{1,1,0,0,0,0,1,1},{1,1,0,0,0,0,1,1},{1,1,0,0,0,0,1,1},{1,1,0,0,0,0,1,1},{1,1,0,0,0,0,1,1},{0,1,1,1,1,1,1,0}},
{{0,0,0,1,1,0,0,0},{0,0,1,1,1,0,0,0},{0,1,0,1,1,0,0,0},{0,0,0,1,1,0,0,0},{0,0,0,1,1,0,0,0},{0,0,0,1,1,0,0,0},{0,0,0,1,1,0,0,0},{0,1,1,1,1,1,0,0}},
{{1,1,1,1,1,1,1,1},{0,0,0,0,0,0,1,0},{0,0,0,0,0,1,0,0},{0,0,0,0,1,0,0,0},{0,0,0,1,0,0,0,0},{0,0,1,0,0,0,0,0},{0,1,0,0,0,0,0,0},{1,1,1,1,1,1,1,1}},
{{1,1,1,1,1,1,1,0},{0,0,0,0,0,0,1,1},{0,0,0,1,1,1,1,0},{0,0,0,0,0,0,1,1},{0,0,0,0,0,0,1,1},{0,0,0,1,1,1,1,0},{0,0,0,0,0,0,1,1},{1,1,1,1,1,1,1,0}},
{{0,0,0,1,0,0,0,0},{0,0,1,1,0,0,0,0},{0,1,0,1,0,0,0,0},{1,0,0,1,0,0,0,0},{1,1,1,1,1,1,1,0},{0,0,0,1,0,0,0,0},{0,0,0,1,0,0,0,0},{0,0,0,1,0,0,0,0}},
{{1,1,1,1,1,1,1,1},{1,1,0,0,0,0,0,0},{1,1,1,1,1,1,1,0},{0,0,0,0,0,0,1,1},{0,0,0,0,0,0,1,1},{1,1,1,1,1,1,1,0},{0,0,0,0,0,0,1,1},{1,1,1,1,1,1,1,0}},
{{0,1,1,1,1,1,1,0},{1,1,0,0,0,0,0,0},{1,1,1,1,1,1,1,0},{1,1,0,0,0,0,1,1},{1,1,0,0,0,0,1,1},{1,1,0,0,0,0,1,1},{1,1,0,0,0,0,1,1},{0,1,1,1,1,1,1,0}},
{{1,1,1,1,1,1,1,1},{0,0,0,0,0,0,1,1},{0,0,0,0,0,1,1,0},{0,0,0,0,1,1,0,0},{0,0,0,1,1,0,0,0},{0,0,1,1,0,0,0,0},{0,1,1,0,0,0,0,0},{1,1,0,0,0,0,0,0}},
{{0,1,1,1,1,1,1,0},{1,1,0,0,0,0,1,1},{1,1,0,0,0,0,1,1},{0,1,1,1,1,1,1,0},{1,1,0,0,0,0,1,1},{1,1,0,0,0,0,1,1},{1,1,0,0,0,0,1,1},{0,1,1,1,1,1,1,0}},
{{0,1,1,1,1,1,1,0},{1,1,0,0,0,0,1,1},{1,1,0,0,0,0,1,1},{0,1,1,1,1,1,1,1},{0,0,0,0,0,0,1,1},{0,0,0,0,0,0,1,1},{0,0,0,0,0,0,1,1},{0,1,1,1,1,1,1,0}}
};

void anim_numero(int n)
{
    if(n<0) n=0;
    if(n>9) n=9;

    for(int t=0;t<1400;t++){
        for(int f=0;f<8;f++){
            apagar_matriz();
            for(int c=0;c<8;c++)
                if(numeros[n][f][c])
                    dibujar_pixel(f,c);
            vTaskDelay(pdMS_TO_TICKS(8));
        }
    }
}

//--------------------------------------------------//
// LOGICA

int verificar_acierto(const EstadoJuego *est, int fila, int columna)
{
    for (int i = 0; i < est->total_objetivos; i++)
        if (est->objetivos[i][0] == fila &&
            est->objetivos[i][1] == columna)
            return 1;
    return 0;
}

static void update_game(EstadoJuego *e)
{
    if (!boton_presionado(BTN_SELECT)) return;

    if (e->fase == FASE_X)
    {
        if (e->total_objetivos < 8)
        {
            e->objetivos[e->total_objetivos][0] = e->cursor_fila;
            e->objetivos[e->total_objetivos][1] = e->cursor_columna;
            e->total_objetivos++;

            anim_confirmar(e->cursor_fila, e->cursor_columna);
        }

        if (e->total_objetivos == 8)
        {
            anim_num2();
            e->fase = FASE_Y;
        }
    }
    else
    {
        e->intentos++;

        if (verificar_acierto(e, e->cursor_fila, e->cursor_columna))
        {
            e->aciertos++;
            anim_ok();
        }
        else
        {
            anim_error();
        }

        // 🔥 MOSTRAR ACIERTOS ANTES DEL RESET
        if (e->intentos >= 10)
        {
            anim_numero(e->aciertos);

            e->cursor_fila = 0;
            e->cursor_columna = 0;
            e->total_objetivos = 0;
            e->fase = FASE_X;
            e->intentos = 0;
            e->aciertos = 0;

            apagar_matriz();
            return;
        }
    }

    vTaskDelay(pdMS_TO_TICKS(150));
}

//--------------------------------------------------//
// RENDER

void render(EstadoJuego *e)
{
    for (int i = 0; i < 50; i++)
    {
        apagar_matriz();

        gpio_set_level(PINES_FILAS[e->cursor_fila], 1);

        if (e->cursor_columna < 4)
            gpio_set_level(PINES_ROJO[e->cursor_columna], 0);
        else
            gpio_set_level(PINES_VERDE[e->cursor_columna - 4], 0);

        vTaskDelay(pdMS_TO_TICKS(2));
    }
}

//--------------------------------------------------//

void app_main(void)
{
    gpio_init();

    while (1)
    {
        handle_input(&estado);
        update_game(&estado);
        render(&estado);
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}