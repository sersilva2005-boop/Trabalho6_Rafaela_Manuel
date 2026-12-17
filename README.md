# Trabalho n.º 6 — Quantização e Reprodução Gráfica

Computação Multimédia · 2026/2027  
Rafaela Barbosa · 55932  
Manuel Silva · 55697

## Começar no Mac

1. Extrai o ZIP. No VS Code, abre a pasta Trabalho6 que contém Iniciar.command.
2. Escolhe Terminal → New Terminal. Executa `bash Iniciar.command`. Também podes usar ⇧⌘B.
3. O programa compila, processa a fotografia da rua e abre no navegador uma página local com cinco comparações. Clica numa imagem para a veres em tamanho real. A página só mostra os resultados. Os controlos estão no Terminal.
4. No Terminal, escolhe 1 para a rua, 2 para o gradiente, 3 para escolher uma fotografia PNG ou JPEG ou 4 para usar o pôr do sol. Carrega em Enter para aceitar cada valor sugerido. A opção 0 termina o programa.

Antes de compilar, podes abrir exemplos/teste_1/index.html no Safari. Mantém as imagens na mesma pasta que o HTML.

## Dependências e compilação

São necessários C++17, ferramentas de linha de comandos da Apple e OpenCV 4 ou 5 com core, imgproc e imgcodecs. Se já tens OpenCV a funcionar, experimenta o arranque diretamente. Se faltar o compilador, termina a instalação que o Mac apresentar e repete o comando. Se faltar o OpenCV, instala-o com `brew install opencv pkg-config`. Caso não tenhas Homebrew, consulta https://brew.sh/ e depois usa `brew install opencv pkg-config`.

Para compilar à mão com pkg-config, a partir de Trabalho6, executa no Terminal

```bash
mkdir -p build
c++ -std=c++17 -O2 src/*.cpp $(pkg-config --cflags --libs opencv5 || pkg-config --cflags --libs opencv4) -o build/trabalho6
./build/trabalho6 imagens/gradiente.png 4 4 2 10 1
```

O executável escreve na última linha o caminho para o HTML. Abre-o com o Finder. Cada execução cria uma pasta nova dentro de resultados. Para usar uma fotografia com espaços no nome, escreve o caminho entre aspas.

## Parâmetros pela ordem dos argumentos

| Argumento após a imagem | Valores | Por omissão | Efeito |
|---|---|---|---|
| Níveis por canal | 2 a 256 | 4 | Com 4 níveis, cada canal pode valer 0, 85, 170 ou 255. |
| Lado da matriz de Bayer | 2, 4 ou 8 | 4 | Define o período do padrão a preto e branco. |
| Tons de Floyd–Steinberg | 2 a 256 | 2 | Aumentar o valor permite mais cinzentos. |
| Lado do bloco em píxeis | 2 a 128 | 10 | Blocos maiores produzem pontos maiores e menos detalhe. |
| Escala da letra | 1 a 16 | 1 | Com escala 2, cada célula ocupa 12 × 16 píxeis. |

São configurações de demonstração. Se o docente atribuiu valores individuais, regista-os e usa-os nos testes.

## Organização e defesa

- src/main.cpp lê a entrada uma vez, valida os argumentos, aplica os dois métodos a cada imagem e escreve os resultados. Os nomes dos PNG identificam método, parâmetro e versão.
- src/metodos.hpp declara as funções e os valores iniciais.
- src/manual.cpp usa acesso direto aos píxeis. src/opencv.cpp usa operações da biblioteca. Nos dois casos, a quantização uniforme mantém a cor e os restantes métodos usam cinzentos.
- imagens contém duas fotografias e um gradiente sintético. Em exemplos, teste_1 e teste_5 mostram a rua nos ensaios A e B. teste_2 e teste_6 mostram o gradiente. teste_3 e teste_4 mostram o pôr do sol. A usa 4 4 2 10 1 e B usa 8 8 4 20 2.

### Como seguir um píxel

1. **Quantização.** Com quatro níveis, o passo é 255/(4−1) = 85. Um canal de valor 130 fica em 170 porque 130/85 arredonda para 2. A versão OpenCV guarda previamente os 256 resultados numa tabela LUT.
2. **Bayer.** Numa matriz 2 × 2, o primeiro índice é 0. O limiar é 255 × (0 + 0,5)/4 = 31,875. Um cinzento de 100 fica branco nessa posição. A posição seguinte tem índice 2 e o mesmo cinzento fica preto. A versão manual usa o resto da divisão e a outra repete e recorta a matriz.
3. **Floyd–Steinberg.** Com dois tons, um valor de 100 sem erro anterior passa a 0. O erro de 100 segue para a direita (43,75), baixo-esquerda (18,75), baixo (31,25) e baixo-direita (6,25). O erro exterior perde-se. A versão manual guarda duas linhas. A outra usa uma margem e scaleAdd para distribuir parte do erro. A ordem de processamento importa.
4. **Pontos.** A área desejada é a fração de escuridão vezes a área do bloco. O raio é a raiz quadrada dessa área dividida por π dentro da raiz. A versão manual compara distâncias ao quadrado. A função circle tem regras próprias para arredondar os contornos. Os círculos podem ser cortados pelos limites das células, deixando cantos brancos em zonas escuras.
5. **ASCII.** A média de cada bloco seleciona um símbolo da escala “ .:-+*#@”. A versão manual lê os bits de uma fonte 5 × 7. A outra usa putText. As fontes têm espessuras diferentes. Nas duas técnicas por blocos, as médias usam apenas os píxeis existentes e o desenho é recortado na margem.

### Demonstração rápida

Abre o gradiente com os valores iniciais. Repete com 8, 8, 4, 7 e 2. Compara os patamares de cor, a repetição da matriz e o tamanho das letras. Para isolar um efeito, varia apenas um parâmetro de cada vez. Para o relatório, compara também os resultados da opção 4.

O enunciado exige histórico real no GitHub, acesso do docente, relatório e defesa individual. Ambos devem compreender e conseguir modificar o código. Este pacote contém a implementação e exemplos de execução.

## Fotografia do pôr do sol

A opção 4 do menu processa imagens/IMG_1151.jpg (1536 × 2048). A fotografia acompanha o projeto. Abre exemplos/teste_3/index.html para ver o ensaio A ou exemplos/teste_4/index.html para o ensaio B. Para repetir os ensaios diretamente na pasta Trabalho6, executa

```bash
bash Iniciar.command imagens/IMG_1151.jpg 4 4 2 10 1
bash Iniciar.command imagens/IMG_1151.jpg 8 8 4 20 2
```

O céu permite comparar as bandas de cor. No telhado, observa a diagonal e as linhas das telhas à escala original. As páginas 8 e 9 do relatório analisam estes resultados.
