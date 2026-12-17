#include "metodos.hpp"
#include <vector>

// O OpenCV só fornece a matriz e o acesso aos dados nesta versão.
namespace manual {
using cv::Mat;
using cv::Vec3b;

static int cinzento(Vec3b cor) {
    // O OpenCV guarda os canais pela ordem azul, verde, vermelho.
    return std::lround(0.114*cor[0] + 0.587*cor[1] + 0.299*cor[2]);
}

static int nivel(double valor, int n) {
    double passo = 255.0 / (n-1);
    int indice = std::lround(std::clamp(valor, 0.0, 255.0) / passo);
    return std::lround(indice * passo);
}

Mat quantizar(const Mat& img, int n) {
    Mat saida(img.size(), CV_8UC3);
    for (int y=0; y<img.rows; ++y)
        for (int x=0; x<img.cols; ++x)
            for (int c=0; c<3; ++c)
                saida.at<Vec3b>(y,x)[c] = nivel(img.at<Vec3b>(y,x)[c], n);
    return saida;
}

// Os quadrantes repetem a matriz anterior com quatro deslocamentos.
static int bayer(int y, int x, int lado) {
    if (lado==1) return 0;
    const int base[2][2] = {{0,2},{3,1}};
    int m = lado/2;
    return 4*bayer(y%m,x%m,m) + base[y/m][x/m];
}

Mat ordenar(const Mat& img, int lado) {
    Mat saida(img.size(),CV_8U);
    for (int y=0; y<img.rows; ++y)
        for (int x=0; x<img.cols; ++x) {
            double limiar = 255.0*(bayer(y%lado,x%lado,lado)+0.5)/(lado*lado);
            saida.at<uchar>(y,x) = cinzento(img.at<Vec3b>(y,x)) > limiar ? 255 : 0;
        }
    return saida;
}

Mat difundir(const Mat& img, int tons) {
    Mat saida(img.size(),CV_8U);
    // Duas linhas bastam. As posições extra absorvem o erro fora da imagem.
    std::vector<double> atual(img.cols+2), seguinte(img.cols+2);
    for (int y=0; y<img.rows; ++y) {
        for (int x=0; x<img.cols; ++x) {
            double v = cinzento(img.at<Vec3b>(y,x)) + atual[x+1];
            int q = nivel(v,tons);
            saida.at<uchar>(y,x) = q;
            double erro = (v-q)/16.0;
            atual[x+2] += 7*erro;
            seguinte[x] += 3*erro;
            seguinte[x+1] += 5*erro;
            seguinte[x+2] += erro;
        }
        atual.swap(seguinte);
        std::fill(seguinte.begin(),seguinte.end(),0.0);
    }
    return saida;
}

// A largura e a altura já estão recortadas nos blocos incompletos.
static double media(const Mat& img, int x, int y, int w, int h) {
    double soma=0;
    for (int j=0; j<h; ++j)
        for (int i=0; i<w; ++i)
            soma += cinzento(img.at<Vec3b>(y+j,x+i));
    return soma/(w*h);
}

Mat pontos(const Mat& img, int lado) {
    Mat saida(img.size(),CV_8U);
    for (int y=0; y<img.rows; y+=lado)
        for (int x=0; x<img.cols; x+=lado) {
            int w=std::min(lado,img.cols-x), h=std::min(lado,img.rows-y);
            // A área do círculo aumenta com a escuridão. O bloco corta o excesso.
            double r2 = (1-media(img,x,y,w,h)/255.0)*w*h/3.14159265;
            for (int j=0; j<h; ++j)
                for (int i=0; i<w; ++i) {
                    double dx=i-(w-1)/2.0, dy=j-(h-1)/2.0;
                    saida.at<uchar>(y+j,x+i) = dx*dx+dy*dy < r2 ? 0 : 255;
                }
        }
    return saida;
}

Mat ascii(const Mat& img, int s) {
    // Fonte própria. Cada linha contém cinco bits, um por coluna.
    const int fonte[8][7] = {
        {0,0,0,0,0,0,0}, {0,0,0,0,0,4,0}, {0,4,0,0,0,4,0},
        {0,0,0,14,0,0,0}, {0,4,4,31,4,4,0}, {0,21,14,31,14,21,0},
        {10,10,31,10,31,10,10}, {14,17,23,23,23,16,15}
    };
    Mat saida(img.size(),CV_8U);
    for (int y=0; y<img.rows; y+=8*s)
        for (int x=0; x<img.cols; x+=6*s) {
            int w=std::min(6*s,img.cols-x), h=std::min(8*s,img.rows-y);
            int k=std::lround((255-media(img,x,y,w,h))*7/255);
            for (int j=0; j<h; ++j)
                for (int i=0; i<w; ++i) {
                    int linha=j/s, coluna=i/s;
                    bool tinta = linha<7 && coluna<5 && (fonte[k][linha] & (16>>coluna));
                    saida.at<uchar>(y+j,x+i)=tinta ? 0 : 255;
                }
        }
    return saida;
}
}
