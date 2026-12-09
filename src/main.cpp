
#include <SDL3/SDL_main.h>
#include "SDL_all.h"


#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

//プログラムオブジェクトを作成する
// vsrc:バーテックスシェーダー(頂点シェーダー)のソースプログラムの文字列を格納
// fsrc:フラグメントシェーダーのソースプログラムの文字列
GLuint createProgram(const char *vsrc, const char *fsrc){
    // 空のプログラムオブジェクトを作成する
    const GLuint program(glCreateProgram());

    if(vsrc != NULL){
        //バーテックスシェーダーオブジェクトを作成する
        const GLuint vodj(glCreateShader(GL_VERTEX_SHADER));
        glShaderSource(vodj, 1, &vsrc, NULL);
        glCompileShader(vodj);

        //バーテックスシェーダーのシェーダーオブジェクトを組み込む
        glAttachShader(program,vodj);
        glDeleteShader(vodj);
    }

    if(vsrc != NULL){
        //フラグメントシェーダーオブジェクトを作成する
        const GLuint fobj(glCreateShader(GL_FRAGMENT_SHADER));
        glShaderSource(fobj, 1, &fsrc, NULL);
        glCompileShader(fobj);

        //フラグメントシェーダーのシェーダーオブジェクトを組み込む
        glAttachShader(program,fobj);
        glDeleteShader(fobj);
    }
    
    //プログラムオブジェクトをリンクする
    glBindAttribLocation(program, 0, "position");
    glBindFragDataLocation(program, 0, "fragment");
    glLinkProgram(program);

    //作ったプログラムオブジェクトを返す
    return program;
}



int main(int argc, char* argv[]) {

    SDL_Window *window;                    // ポインタを宣言する
    bool done = false;

    SDL_Init(SDL_INIT_VIDEO);              // SDL3初期化する

    // Create an application window with the following settings:
    window = SDL_CreateWindow("An SDL3 window", SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_OPENGL);
    SDL_GL_CreateContext(window);//OpenGLのコンテキストの作成


    // ウィンドウの生成に成功したかチェックする
    if (window == NULL) {
        // ここを通ったならばウィンドウを生成できなかった...
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "ウィンドウを生成できなかった: %s\n", SDL_GetError());
        return 1;
    }

    //GLADの初期化
    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)){
        std::cerr << "Can't initialize OpenGL" << std::endl;
        return 1;
    }

    //バーテックスシェーダーソースプログラム
    static const GLchar vsrc[]= 
    "#version 150 core\n"
    "in vec4 position;\n" 
    "void main(){\n"
    "    gl_Position = position;\n"
    "}\n";

    //フラグメントシェーダーのソースプログラム
    static const GLchar fsrc[] = 
    "#version 150 core\n"
    "out vec4 fragment;\n"
    "void main(){\n"
    "    flagment = vec4(1.0, 0.0, 0.0, 1.0);\n"
    "}\n";

    //プログラムオブジェクトを作成する
    const GLuint program(createProgram(vsrc, fsrc));


    while (!done) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                done = true;
            }
        }

        //OpenGLここから
        glClear(GL_COLOR_BUFFER_BIT);

        //シェーダープログラムの使用開始
        //明日はここから
        glUseProgram(program);        

        


    }

    // ウィンドウを閉じて破棄する
    SDL_DestroyWindow(window);
    // 終了処理
    SDL_Quit();
    return 0;
}

