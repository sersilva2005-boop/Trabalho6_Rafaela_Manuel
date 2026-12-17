#!/bin/bash
set -eo pipefail
cd "$(dirname "$0")"
export PATH="/opt/homebrew/bin:/usr/local/bin:$PATH"

echo "Trabalho 6 | Quantização e Reprodução Gráfica"
if [[ $(uname -s) == Darwin ]] && ! xcrun --find clang++ >/dev/null 2>&1; then
    echo "Instala as ferramentas de programação da Apple e volta a executar este ficheiro."
    xcode-select --install
    exit 1
fi

# O Homebrew pode instalar os cabeçalhos em include/opencv5 ou include/opencv4.
prefix=""
if command -v brew >/dev/null; then
    prefix="$(brew --prefix opencv 2>/dev/null || true)"
    if [[ -n "$prefix" ]]; then
        export PKG_CONFIG_PATH="$prefix/lib/pkgconfig:${PKG_CONFIG_PATH:-}"
    fi
fi
mkdir -p build
compilar() {
    local pacote raiz inc
    for pacote in opencv5 opencv4 opencv; do
        if pkg-config --exists "$pacote" 2>/dev/null; then
            echo "A compilar com $pacote ($(pkg-config --modversion "$pacote"))…"
            c++ -std=c++17 -O2 -Wall -Wextra src/*.cpp $(pkg-config --cflags --libs "$pacote") -o build/trabalho6
            return
        fi
    done
    # Alternativa para instalações sem pkg-config.
    for raiz in "$prefix" /opt/homebrew/opt/opencv /usr/local/opt/opencv /opt/homebrew /usr/local /usr; do
        [[ -n "$raiz" ]] || continue
        for inc in "$raiz/include/opencv5" "$raiz/include/opencv4" "$raiz/include"; do
            if [[ -f "$inc/opencv2/core.hpp" ]]; then
                echo "A compilar com os cabeçalhos de $inc…"
                c++ -std=c++17 -O2 -Wall -Wextra src/*.cpp -I"$inc" -L"$raiz/lib" \
                    -lopencv_imgcodecs -lopencv_imgproc -lopencv_core -o build/trabalho6
                return
            fi
        done
    done
    echo "Não encontrei opencv2/core.hpp. Verifica a instalação com brew list opencv | grep 'opencv2/core.hpp'." >&2
    return 1
}
compilar

executar() {
    ./build/trabalho6 "$@" | tee build/ultima.txt
    pagina="$(tail -n 1 build/ultima.txt)"
    if [[ $(uname -s) == Darwin ]]; then open "$pagina"; fi
}
if [[ $# -gt 0 ]]; then
    executar "$@"
    exit
fi
executar imagens/rua.jpg
while true; do
    echo
    echo "1  Rua à noite     2  Gradiente     3  Escolher fotografia     4  Pôr do sol     0  Sair"
    read -r -p "Opção [0]: " opcao || exit 0
    case "$opcao" in
        1) foto=imagens/rua.jpg ;;
        2) foto=imagens/gradiente.png ;;
        3) foto=$(osascript -e 'POSIX path of (choose file with prompt "Escolhe uma imagem PNG ou JPEG" of type {"public.png", "public.jpeg"})') || continue ;;
        4) foto=imagens/IMG_1151.jpg ;;
        0|"") exit 0 ;;
        *) continue ;;
    esac
    read -r -p "Níveis por canal de 2 a 256 [4]: " n
    read -r -p "Lado da matriz de Bayer, 2, 4 ou 8 [4]: " m
    read -r -p "Tons de Floyd–Steinberg de 2 a 256 [2]: " t
    read -r -p "Bloco de pontos de 2 a 128 [10]: " b
    read -r -p "Escala ASCII de 1 a 16 [1]: " s
    if ! ./build/trabalho6 "$foto" "${n:-4}" "${m:-4}" "${t:-2}" "${b:-10}" "${s:-1}" | tee build/ultima.txt; then
        echo "Verifica a imagem e os valores introduzidos."
        continue
    fi
    if [[ $(uname -s) == Darwin ]]; then open "$(tail -n 1 build/ultima.txt)"; fi
done
