#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

static char *song[] = {
    "First Line",
    "Second Line",
    "Third Line"
};

static int page_counter = 0;
static int page_max = 3;

bool setup_window(
    SDL_Window **window,
    SDL_Renderer **renderer,
    SDL_Rect *bounds)
{
    SDL_DisplayID primary_display_id;

    primary_display_id = SDL_GetPrimaryDisplay();
    if (primary_display_id == 0 ||
        !SDL_GetDisplayBounds(primary_display_id, bounds))
    {
        return false;
    }

    return SDL_CreateWindowAndRenderer(
        "TESTE JANELA",
        bounds->h,
        bounds->w,
        SDL_WINDOW_FULLSCREEN,
        window,
        renderer);
}

int main(void)
{
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_Surface *text;
    SDL_Texture *texture = NULL;
    SDL_Rect window_bounds;
    bool done = false;
    const char *base_path;
    char *font_path = NULL;
    TTF_Font *font;

    float tex_w = 0.0f,
          tex_h = 0.0f;

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    if (!TTF_Init())
    {
        fprintf(stderr, "TTF_Init failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    if (!setup_window(&window, &renderer, &window_bounds))
    {
        fprintf(stderr, "Window setup failed: %s\n", SDL_GetError());
        if (renderer)
        {
            SDL_DestroyRenderer(renderer);
        }
        if (window)
        {
            SDL_DestroyWindow(window);
        }
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    base_path = SDL_GetBasePath();
    if (!base_path ||
        SDL_asprintf(
            &font_path,
            "%sassets/JetBrainsMono/JetBrainsMono-Bold.ttf",
            base_path) < 0)
    {
        fprintf(stderr, "Could not resolve the font path: %s\n", SDL_GetError());
        SDL_free(font_path);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    font = TTF_OpenFont(font_path, 24.0f);
    SDL_free(font_path);
    if (!font)
    {
        fprintf(stderr, "Could not load font: %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Color white = {255, 255, 255, 255};

    while (!done)
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                done = true;
            }
            else if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_RIGHT)
            {
                page_counter = page_counter + 1 >= page_max
                                   ? 0
                                   : page_counter + 1;
            }
            else if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_LEFT)
            {
                page_counter = page_counter - 1 < 0
                                   ? page_max - 1
                                   : page_counter - 1;
            }

            text = TTF_RenderText_Blended(font, song[page_counter], 0, white);

            if (text)
            {
                tex_w = text->w;
                tex_h = text->h;
                texture = SDL_CreateTextureFromSurface(renderer, text);
                SDL_DestroySurface(text);
            }

            SDL_SetRenderDrawColor(renderer, 15, 18, 24, 255);
            SDL_RenderClear(renderer);

            SDL_FRect dst = {window_bounds.w / 2 - tex_w / 2, window_bounds.h / 2 - tex_h / 2, tex_w, tex_h};
            SDL_RenderTexture(renderer, texture, NULL, &dst);

            SDL_RenderPresent(renderer);
        }
    }

    if (texture)
    {
        SDL_DestroyTexture(texture);
    }

    TTF_CloseFont(font);
    TTF_Quit();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
