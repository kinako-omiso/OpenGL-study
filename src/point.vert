#version 150 core //GLSLのバージョン指定、150がGLSL1.5を使用することを指す。coreはCore Profileを用いることを指す。

in vec4 position; //レンダリングパイプラインを流れてきたデータを受け取るin変数をpositionという名前の変数に格納,基本は頂点データ。attribute変数とも言う。頂点バッファオブジェクトに格納(GPU上のメモリ)

void main(){
    gl_Position = position;
}