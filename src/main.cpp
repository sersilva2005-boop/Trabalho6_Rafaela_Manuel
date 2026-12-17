#include "metodos.hpp"
#include <opencv2/imgcodecs.hpp>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
namespace fs=std::filesystem;
using namespace std;

int numero(const string& texto, int min, int max) {
    size_t fim;
    int n=stoi(texto,&fim);
    if (fim!=texto.size() || n<min || n>max)
        throw invalid_argument("Parâmetro inválido: "+texto);
    return n;
}

void guardar(const fs::path& caminho, const cv::Mat& img) {
    if (!cv::imwrite(caminho.string(),img))
        throw runtime_error("Não foi possível guardar "+caminho.string());
}

int main(int argc, char** argv) try {
    if (argc>7) throw invalid_argument("Usa: trabalho6 imagem niveis bayer tons bloco escala");
    string ficheiro=argc>1 ? argv[1] : "imagens/rua.jpg";
    Parametros p;
    if (argc>2) p.niveis=numero(argv[2],2,256);
    if (argc>3) p.bayer=numero(argv[3],2,8);
    if (p.bayer!=2 && p.bayer!=4 && p.bayer!=8)
        throw invalid_argument("Bayer tem de ser 2, 4 ou 8.");
    if (argc>4) p.tons=numero(argv[4],2,256);
    if (argc>5) p.bloco=numero(argv[5],2,128);
    if (argc>6) p.escala=numero(argv[6],1,16);
    cv::Mat img=cv::imread(ficheiro,cv::IMREAD_COLOR);
    if (img.empty()) throw runtime_error("Não consegui ler a imagem. Experimenta PNG ou JPEG.");
    fs::path pasta="resultados";
    fs::create_directories(pasta);
    int id=1;
    while (!fs::create_directory(pasta/("teste_"+to_string(id)))) ++id;
    pasta/="teste_"+to_string(id);
    guardar(pasta/"original.png",img);
    ofstream pagina(pasta/"index.html");
    pagina.exceptions(ios::badbit|ios::failbit);
    pagina << R"HTML(<!doctype html><html lang="pt-PT"><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Trabalho 6 · Comparação</title>
<style>
*{box-sizing:border-box}body{background:#101820;color:#f4f4ed;font:16px system-ui;margin:4vw auto;width:92%;max-width:1550px}
small,b{color:#8ce4ca;letter-spacing:.1em}h1{font-size:clamp(28px,4vw,60px);letter-spacing:-.045em;margin:.4em 0}
p{color:#b4c3ce}section{border-top:1px solid #435260;margin:36px 0;padding-top:20px}
h2{font-size:24px;margin:6px 0}div{display:grid;grid-template-columns:repeat(3,1fr);gap:16px}
figure{margin:0;min-width:0}img{width:100%;display:block;border-radius:5px}figcaption{margin-bottom:10px}
@media(max-width:740px){div{grid-template-columns:1fr}}
</style><small>COMPUTAÇÃO MULTIMÉDIA &nbsp; / &nbsp; TRABALHO 06</small>
<h1>Quantização e Reprodução Gráfica</h1>
<p>Rafaela Barbosa · 55932 &nbsp; / &nbsp; Manuel Silva · 55697</p>
<p>Abre cada imagem para observar os píxeis à escala original. Dimensões de entrada em píxeis — )HTML"
           << img.cols << " × " << img.rows << "</p>";
    using Metodo=cv::Mat(*)(const cv::Mat&,int);
    auto comparar=[&](string nome,string titulo,string chave,int valor,Metodo a,Metodo b) {
        cout << titulo << " (" << chave << " = " << valor << ")" << endl;
        string base=nome+"_"+chave+"_"+to_string(valor);
        guardar(pasta/(base+"_manual.png"),a(img,valor));
        guardar(pasta/(base+"_opencv.png"),b(img,valor));
        pagina<<"<section><b>"<<chave<<" = "<<valor<<"</b><h2>"<<titulo<<"</h2><div>";
        auto figura=[&](string arquivo,string legenda){
            pagina<<"<figure><figcaption>"<<legenda<<"</figcaption><a href='"<<arquivo
                  <<"'><img alt='"<<legenda<<"' src='"<<arquivo<<"'></a></figure>";
        };
        figura("original.png","Original");
        figura(base+"_manual.png","Manual");
        figura(base+"_opencv.png","OpenCV");
        pagina<<"</div></section>";
    };
    comparar("01_uniforme","01 · Quantização uniforme","niveis",p.niveis,manual::quantizar,biblioteca::quantizar);
    comparar("02_bayer","02 · Dithering ordenado","matriz",p.bayer,manual::ordenar,biblioteca::ordenar);
    comparar("03_floyd","03 · Floyd–Steinberg","tons",p.tons,manual::difundir,biblioteca::difundir);
    comparar("04_pontos","04 · Meios-tons por pontos","bloco",p.bloco,manual::pontos,biblioteca::pontos);
    comparar("05_ascii","05 · Arte ASCII","escala",p.escala,manual::ascii,biblioteca::ascii);
    pagina<<"</html>";
    pagina.close();
    cout << (pasta/"index.html").string() << endl;
    return 0;
} catch(const exception& e) {
    cerr<<"Erro: "<<e.what()<<endl;
    return 1;
}
