#include "metodos.hpp"
#include <opencv2/imgproc.hpp>

namespace biblioteca {
using namespace cv;

static Mat cinzento(const Mat& img) {
    Mat g;
    cvtColor(img,g,COLOR_BGR2GRAY);
    return g;
}

Mat quantizar(const Mat& img, int n) {
    // A tabela evita repetir a fórmula por cada canal e píxel.
    Mat tabela(1,256,CV_8U), saida;
    double passo=255.0/(n-1);
    for (int i=0; i<256; ++i)
        tabela.at<uchar>(0,i)=std::lround(std::round(i/passo)*passo);
    LUT(img,tabela,saida);
    return saida;
}

Mat ordenar(const Mat& img, int lado) {
    Mat matriz=Mat::zeros(1,1,CV_32F);
    for (int m=1; m<lado; m*=2) {
        Mat a=4*matriz, b=a+2, c=a+3, d=a+1, topo, fundo;
        hconcat(a,b,topo);
        hconcat(c,d,fundo);
        vconcat(topo,fundo,matriz);
    }
    Mat limiares, g, saida;
    matriz=(matriz+0.5)*(255.0/(lado*lado));
    repeat(matriz,(img.rows+lado-1)/lado,(img.cols+lado-1)/lado,limiares);
    cinzento(img).convertTo(g,CV_32F);
    compare(g,limiares(Rect(0,0,img.cols,img.rows)),saida,CMP_GT);
    return saida;
}

Mat difundir(const Mat& img, int tons) {
    // A margem absorve o erro que sai da imagem sem o devolver ao interior.
    Mat g, trabalho, saida(img.size(),CV_8U);
    cinzento(img).convertTo(g,CV_64F);
    copyMakeBorder(g,trabalho,0,1,1,1,BORDER_CONSTANT,Scalar(0));
    const Mat pesos = Mat(Matx<double,1,3>(3.0/16,5.0/16,1.0/16));
    double passo=255.0/(tons-1);
    for (int y=0; y<g.rows; ++y)
        for (int x=0; x<g.cols; ++x) {
            double v=trabalho.at<double>(y,x+1);
            int q=std::lround(std::round(std::clamp(v,0.0,255.0)/passo)*passo);
            saida.at<uchar>(y,x)=q;
            trabalho.at<double>(y,x+2)+=(v-q)*7/16;
            // A difusão é sequencial. A região de interesse cobre os três vizinhos de baixo.
            Mat vizinhos=trabalho(Rect(x,y+1,3,1));
            scaleAdd(pesos,v-q,vizinhos,vizinhos);
        }
    return saida;
}

Mat pontos(const Mat& img, int lado) {
    Mat g=cinzento(img), saida(img.size(),CV_8U,Scalar(255));
    for (int y=0; y<g.rows; y+=lado)
        for (int x=0; x<g.cols; x+=lado) {
            Rect r(x,y,std::min(lado,g.cols-x),std::min(lado,g.rows-y));
            double tinta=1-mean(g(r))[0]/255.0;
            if (tinta<=0) continue;
            double raio=std::sqrt(tinta*r.area()/CV_PI);
            // Quatro bits fracionários permitem centrar os pontos entre píxeis.
            Mat bloco=saida(r);
            circle(bloco,Point((r.width-1)*8,(r.height-1)*8),
                   std::lround(raio*16),Scalar(0),FILLED,LINE_8,4);
        }
    return saida;
}

Mat ascii(const Mat& img, int s) {
    Mat g=cinzento(img), saida(img.size(),CV_8U,Scalar(255));
    const std::string escala=" .:-+*#@";
    for (int y=0; y<g.rows; y+=8*s)
        for (int x=0; x<g.cols; x+=6*s) {
            Rect r(x,y,std::min(6*s,g.cols-x),std::min(8*s,g.rows-y));
            int k=std::lround((255-mean(g(r))[0])*7/255);
            if (!k) continue;
            Mat bloco=saida(r);
            putText(bloco,escala.substr(k,1),Point(0,6*s),FONT_HERSHEY_PLAIN,
                    0.48*s,Scalar(0),s,LINE_8);
        }
    return saida;
}
}
