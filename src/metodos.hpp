#pragma once
#include <opencv2/core.hpp>
#include <algorithm>
#include <cmath>
#include <string>

struct Parametros {
    int niveis = 4;  // níveis por canal na quantização
    int bayer = 4;   // lado da matriz de limiares
    int tons = 2;    // níveis de cinzento em Floyd–Steinberg
    int bloco = 10;  // lado da célula de meios-tons
    int escala = 1;  // tamanho de cada píxel da letra 5x7
};

namespace manual {
cv::Mat quantizar(const cv::Mat&, int);
cv::Mat ordenar(const cv::Mat&, int);
cv::Mat difundir(const cv::Mat&, int);
cv::Mat pontos(const cv::Mat&, int);
cv::Mat ascii(const cv::Mat&, int);
}
namespace biblioteca {
cv::Mat quantizar(const cv::Mat&, int);
cv::Mat ordenar(const cv::Mat&, int);
cv::Mat difundir(const cv::Mat&, int);
cv::Mat pontos(const cv::Mat&, int);
cv::Mat ascii(const cv::Mat&, int);
}
