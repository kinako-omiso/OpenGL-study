
#include <SDL3/SDL_main.h>
#include "SDL_all.h"


#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int main(int argc, char* argv[]) {

    SDL_Window *window;                    // ポインタを宣言する
    bool done = false;

    SDL_Init(SDL_INIT_VIDEO);              // SDL3初期化する

    // Create an application window with the following settings:
    window = SDL_CreateWindow(
        "An SDL3 window",                  // ウィンドウのタイトル
        SCREEN_WIDTH,                               // 幅のピクセル数
        SCREEN_HEIGHT,                               // 高さのピクセル数
        SDL_WINDOW_OPENGL                  // フラグ
    );

    // ウィンドウの生成に成功したかチェックする
    if (window == NULL) {
        // ここを通ったならばウィンドウを生成できなかった...
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "ウィンドウを生成できなかった: %s\n", SDL_GetError());
        return 1;
    }

    while (!done) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                done = true;
            }
        }
        
    }

    // ウィンドウを閉じて破棄する
    SDL_DestroyWindow(window);

    // 終了処理
    SDL_Quit();
    return 0;
}

