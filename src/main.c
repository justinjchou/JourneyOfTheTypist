#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "editbox.h"

/* We will use this renderer to draw into this window every frame. */
static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

static const int WIDTH = 1280;
static const int HEIGHT = 960;
static const int BOX_WIDTH = WIDTH / 4;
static const int BOX_HEIGHT = HEIGHT / 6;
TTF_TextEngine *engine;
TTF_Font *font;
TTF_Text *test_text;
SDL_FRect rect = {
    (WIDTH / 2.f) - (BOX_WIDTH / 2.f),
    (HEIGHT / 2.f) + (BOX_HEIGHT * 1.5f),
    BOX_WIDTH,
    BOX_HEIGHT
};

EditBox *edit;

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    SDL_SetAppMetadata("Journey of the Typist", "1.0", "com.journeyofthetypist");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("Journey Of The Typist", WIDTH, HEIGHT, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    // Initialize text, and font
    if (!TTF_Init()) {
        SDL_Log("Couldn't initialize TTF %s", SDL_GetError());
    }
    // Make font path relative to the system, not the directory. 
    const char *font_base = SDL_GetBasePath();
    char font_path[128] = "";
    // snprintf returns a number of bytes to be written, excluding null-terminator.
    SDL_snprintf(font_path, sizeof(font_path), "%s../assets/fonts/NotoSans-Regular.ttf", font_base);
    font = TTF_OpenFont(font_path, 44.0f);
    if (font == NULL) {
        SDL_Log("Couldn't load %g pt font from %s: ", 44.0f, SDL_GetError());
    }
    TTF_SetFontWrapAlignment(font, TTF_HORIZONTAL_ALIGN_CENTER);

    engine = TTF_CreateRendererTextEngine(renderer);
    if (!engine) {
        SDL_Log("Couldn't create renderer text engine: %s", SDL_GetError());
    }

    char text[128] = "Testing the Create Text";
    test_text = TTF_CreateText(engine, font, text, strlen(text));
    TTF_SetTextColor(test_text, 255, 255, 255, 255);

    edit = EditBox_Create(window, renderer, engine, font, &rect);
    if (!edit) {
        SDL_Log("Couldn't create EditBox: %s", SDL_GetError());
    }
    else {
        EditBox_SetFocus(edit, true);
    }

    SDL_SetRenderLogicalPresentation(renderer, WIDTH, HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
    }

    EditBox_HandleEvent(edit, event);

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate)
{
    SDL_SetRenderDrawColorFloat(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE_FLOAT);  /* new color, full alpha. */
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColorFloat(renderer, 0xFF, 0xFF, 0xFF, SDL_ALPHA_OPAQUE_FLOAT);  
    SDL_RenderRect(renderer, &rect);
    EditBox_Draw(edit);
    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    EditBox_Destroy(edit);
    TTF_DestroyRendererTextEngine(engine);
    TTF_CloseFont(font);
    TTF_Quit();
    SDL_Quit();
}
