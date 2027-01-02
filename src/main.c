#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "editbox.h"

/* We will use this renderer to draw into this window every frame. */
static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

static const int WINDOW_WIDTH = 1280;
static const int WINDOW_HEIGHT = 960;
TTF_TextEngine *engine;
TTF_Font *font;
SDL_FRect rect = {
    4.0f,
    4.0f,
    8.0f,
    8.0f
};
// EditBox *edit;

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    SDL_SetAppMetadata("Journey of the Typist", "1.0", "com.journeyofthetypist");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("Journey Of The Typist", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!TTF_Init()) {
        SDL_Log("Couldn't initialize TTF %s", SDL_GetError());
    }

    // SDL_Log("Working Directory: %s", SDL_GetCurrentDirectory());
    // SDL_Log("Base path: %s", SDL_GetBasePath());
    const char *font_base = SDL_GetBasePath();
    char font_path[128] = "";
    SDL_snprintf(font_path, sizeof(font_path), "%s../assets/fonts/NotoSans-Regular.ttf", font_base);
    font = TTF_OpenFont(font_path, 44.0f);
    if (font == NULL) {
        SDL_Log("Couldn't load %g pt font from %s: ", 44.0f, SDL_GetError());
    }

    engine = TTF_CreateSurfaceTextEngine();
    if (!engine) {
        SDL_Log("Couldn't create surface text engine: %s", SDL_GetError());
    }

    char text[128] = "Testing the Create Text";
    TTF_Text *test_text = TTF_CreateText(engine, font, text, strlen(text));
    TTF_SetTextColor(test_text, 255, 255, 255, 255);

    if (!EditBox_Create(window, renderer, engine, font, &rect)) {
        SDL_Log("Couldn't create EditBox: %s", SDL_GetError());
    }

    SDL_SetRenderLogicalPresentation(renderer, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
    }
    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate)
{
    SDL_SetRenderDrawColorFloat(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE_FLOAT);  /* new color, full alpha. */
    /* clear the window to the draw color. */
    SDL_RenderClear(renderer);
    /* put the newly-cleared rendering on the screen. */
    SDL_RenderPresent(renderer);

    SDL_FlushRenderer(renderer);
    TTF_DrawSurfaceText(test_text))

    // EditBox_Draw(edit);

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    /* SDL will clean up the window/renderer for us. */
}
