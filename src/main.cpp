
#include <SDL3/SDL_main.h>
#include "SDL_all.h"

#include <fstream>
#include <vector>
#include <GL/grew.h>

//シェーダーオブジェクトのコンパイル結果を表示
//shader:シェーダーオブジェクト名
//str: コンパイルエラーが発生した場所を示す文字列
GLboolean printShaderInfoLog(GLuint shader, const char *str){
    GLint status;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
    if(status == GL_FALSE){
        std::cerr << "Compile Error in" << str << std::endl;
    }

    //シェーダーのコンパイル時のログの長さを取得する
    GLsizei bufSize;
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &bufSize);

    if(bufSize > 1){
        //シェーダーコンパイル時のログの内容を確認する
        std::vector<GLchar> infoLog(bufSize);
        GLsizei length;
        glGetShaderInfoLog(shader,bufSize,%length,&infoLog[0]);
        std::cerr << &infoLog[0] << std::endl;
    }

    return static_cast<GLboolean>(status);
}

//p78
GLboolean printProgramInfoLog(GLuint program){
    //リンク結果を取得する
    GLint status;
    glGetProgramiv(program,GL_LINK_STATUS, &status);
    if (status == GL_FALSE){
        std::cerr << "Link Error." << std::endl;
    }

    //シェーダーのリンク時の長さを取得する
    GLsizei bufSize;
    glGetProgramiv(program, GL_INFO_LOG_LENGTH, &bufSize);

    if(bufSize > 1){
        //シェーダーリンク時のログの内容を取得する
        std::vector<GLchar> infoLog(bufSize);
        GLsizei length;
        glGetProgramInfoLog(program, bufSize, &length, &infoLog[0]);
        std::cerr << &infoLog[0]<< std::endl;
    }

    return static_cast<GLboolean>(status);

}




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
        if (printShaderInfoLog(vobj, "vertex shader")){
            glAttachShader(program,vodj);
            glDeleteShader(vodj);
        }
        
    }

    if(fsrc != NULL){
        //フラグメントシェーダーオブジェクトを作成する
        const GLuint fobj(glCreateShader(GL_FRAGMENT_SHADER));
        glShaderSource(fobj, 1, &fsrc, NULL);
        glCompileShader(fobj);

        //フラグメントシェーダーのシェーダーオブジェクトを組み込む
        if (printShaderInfoLog(fobj, "fragment shader"))
            glAttachShader(program,fobj);
            glDeleteShader(fobj);
        }
    
    //プログラムオブジェクトをリンクする
    glBindAttribLocation(program, 0, "position");
    glBindFragDataLocation(program, 0, "fragment");
    glLinkProgram(program);

    //作ったプログラムオブジェクトを返す
    if (printProgramInfoLog(program)){
        return program;
    }
    // プログラム・オブジェクトが作成できなければ0を返す
    glDeleteProgram(program);
    return 0;
}

// シェーダのソースファイルを読み込んだメモリを返す
// name:シェーダのソースファイル名
// buffer:読み込んだソースファイルのテキスト
GLchar readShaderSource(const char *name,std::vector<GLchar> &buffer){
    // ファイル名NULL
    if (name == NULL) return false;
    
    //ソースファイルを開く
    std::ifstream file(name, std::ios::binary);// std::ios::binary はフラグの一つ。ファイルをバイト列のまま、変換なしで開く。\nなどを改行として認識しない感じ。
    if (file.fail()){
        //開けなかった
        std::cerr << "Error: Can't open source file" << name << std::endl;
        return false;
    }

    //ファイルの末尾に移動し現在位置=ファイルサイズを得る
    file.seekg(0L,std::ios::end);//seekgは読み込み位置を移動する関数、std::ios::endがフラグ、ファイルの末尾。0Lはそのフラグから何バイトずらすかという話。
    GLsizei length = static_cast<GLsizei>(file.tellg());

    //ファイルサイズのメモリを確保
    buffer.resize(length + 1); //終端文字を入れるための長さ+1

    //ファイルを先頭から読み込む
    file.seekg(0L, std::ios::beg);//読み込み位置を先頭に移動
    file.read(buffer.data(), length);//
    buffer[length] = '\0'; //最後に終端文字を代入？

    if(file.fail()){
        //うまく読み取れなかった
        std::cerr << "Error: Could not read souce file:" << name << std::endl;
        file.close;
        return false;
    }

    //読み込み成功
    file.close();
    return true;    
}

//シェーダのソースファイルを読み込んでプログラムオブジェクトを作成する
// vert: バーテックスシェーダーのソースファイル名
// frag: フラグメントシェーダーのソースファイル名
GLuint loadProgram(const char *vert, const char *frag){
    //シェーダーのソースファイルを読み込む
    std::vector<GLchar> vsrc;
    const bool vstat(readShaderSource(vert, vsrc)); // vstat = (readShaderSource(vert, vsrc)); と同じ意味
    std::vector<GLchar> fsrc;
    const bool fstat(readShaderSource(frag, fsrc));

    //プログラムオブジェクトを作る
    return vstat && fstat ? createProgram(vsrc.data(), fsrc.data()):0;//下記と同じ意味.三項演算子はif文の条件(T/F)?trueの時の返り値:falseの時の返り値
    /*if (vstat && fstat) {
        // 両方とも読み込み成功したときだけプログラムオブジェクトを作る
        return createProgram(vsrc.data(), fsrc.data());
    } else {
        // どっちか片方でも読み込み失敗してたら 0（失敗の印）を返す
        return 0;
    }*/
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
        glUseProgram(program); //プログラムオブジェクトを格納     

        


    }

    // ウィンドウを閉じて破棄する
    SDL_DestroyWindow(window);
    // 終了処理
    SDL_Quit();
    return 0;
}

