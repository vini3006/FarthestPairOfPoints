# Farthest Pair of Points

Cálculo do par de pontos mais distante (diâmetro) de um conjunto no plano, comparando uma solução ingênua `O(n²)` com uma solução `O(n log n)` baseada em casca convexa e *rotating calipers*.

![Linguagem](https://img.shields.io/badge/linguagem-C-blue)
![Padrão](https://img.shields.io/badge/padr%C3%A3o-C99-blue)
![Dependências](https://img.shields.io/badge/depend%C3%AAncias-libm-lightgrey)

<!-- TODO: adicionar screenshot/gif aqui -->
<!-- Sugestão: capturar o terminal executando `./farthestpair`, mostrando a lista de
     pontos, a saída do método "Dummy" e a do método "Casca + Antipodais" com a
     mesma distância (11.18), evidenciando que os dois algoritmos concordam. -->

## Sobre o projeto

O problema tratado é o da **distância máxima entre dois pontos**: dado um conjunto de `n` pontos em R², encontrar o par cuja distância euclidiana é a maior de todas. Esse valor é o *diâmetro* do conjunto e serve como medida de extensão espacial — quão "espalhados" estão os pontos. A formulação é simples, mas a solução direta testa todos os `C(n,2)` pares, o que custa `O(n²)` e se torna inviável rapidamente conforme a entrada cresce. O desafio, portanto, não está em "calcular distâncias", mas em **reduzir o espaço de busca** sem perder a resposta correta.

O projeto implementa duas abordagens no mesmo programa. A primeira é a força bruta (`farthestPairDummy`), com dois laços aninhados. Ela não é competitiva em desempenho, mas é mantida de propósito: por ser trivial de escrever, é difícil de errar, e funciona como **oráculo de validação** para o método otimizado em entradas pequenas. A segunda abordagem (`farthestPairAntipodal`) explora uma propriedade da geometria computacional — o par mais distante sempre está entre vértices da **casca convexa** do conjunto, já que pontos internos nunca compõem o diâmetro. Reduzido o problema à casca, usa-se o fato de que o diâmetro de um polígono convexo ocorre entre **pares antipodais**, percorridos de forma monotônica com *rotating calipers*, sem testar todas as combinações de vértices.

Algumas decisões de implementação valem nota. As comparações de distância usam **distância ao quadrado** (`squaredDist`), evitando chamadas repetidas de `sqrt`; a raiz só é aplicada uma vez, no valor final retornado. A casca convexa é construída pelo algoritmo de **Andrew (monotone chain)**: ordenação por `x` (com `y` como desempate), remoção de duplicatas *in place* — o que evita arestas de comprimento zero e mantém consistentes as decisões de orientação — e duas passagens (casca inferior e superior). As decisões de convexidade são feitas com o **produto vetorial 2D** (`cross`), sem trigonometria nem divisões. O custo total é dominado pela ordenação, `O(n log n)`, enquanto a etapa de calipers é linear no número de vértices da casca.

O trabalho foi desenvolvido na disciplina de Algoritmos e Estruturas de Dados II (Engenharia de Computação, CEFET/RJ – Petrópolis) por **Vinícius Oliveira Barros** e **Bernardo Rezende Tavares Valle**.

## Tecnologias

- **C** (padrão C99 — declarações de variável em `for`, comentários `//`)
- **Biblioteca padrão C**: `<stdio.h>`, `<stdlib.h>` (`qsort`, `malloc`/`free`)
- **libm** (`<math.h>`): `sqrt` — exige *linkar* com `-lm`
- **GCC** (ou Clang) como compilador

Não há bibliotecas de terceiros, gerenciador de pacotes, build system nem configuração de CI/CD. O repositório é um único arquivo-fonte.

## Como rodar localmente

Pré-requisitos: `gcc` (ou `clang`) com suporte a C99 e a `libm` (padrão em Linux/macOS).

```bash
# 1. Clonar
git clone git@github.com:vini3006/FarthestPairOfPoints.git
cd FarthestPairOfPoints

# 2. Compilar (o -lm é obrigatório por causa do sqrt)
gcc farthestpair.c -o farthestpair -lm -std=c99 -Wall

# 3. Executar
./farthestpair
```

Não há variáveis de ambiente nem argumentos de linha de comando. O conjunto de pontos é **fixo no código**, no vetor `pontos` dentro de `main()` (`farthestpair.c`). Para testar outra entrada, edite esse vetor (e o tamanho `10` usado nas chamadas) e recompile.

Saída esperada com os pontos que já vêm no código:

```
Pontos:
(0.00, 0.00), (10.00, 0.00), (10.00, 5.00), (0.00, 5.00), (2.00, 1.00), (3.00, 4.00), (7.00, 2.00), (6.00, 4.00), (5.00, 1.00), (8.00, 3.00)

Dummy: O par de pontos mais distantes é: (0.00, 0.00) - (10.00, 5.00)
Distancia (dummy): 11.18

Casca + Antipodais: O par de pontos mais distantes é: (0.00, 0.00) - (10.00, 5.00)
Distancia (antipodais): 11.18
```

Os dois métodos devem sempre retornar a mesma distância — é assim que se valida o algoritmo otimizado.

## Organização do código

O projeto é um único executável de linha de comando, sem camadas ou serviços. A estrutura interna do `farthestpair.c` se divide em:

| Elemento | Papel |
| --- | --- |
| `Point` | Struct com as coordenadas `x` e `y` (double). |
| `squaredDist` | Distância ao quadrado entre dois pontos (evita `sqrt` repetido). |
| `cross` | Produto vetorial 2D — orientação de um trio de pontos. |
| `cmpPoints` | Comparador para `qsort` (ordena por `x`, depois por `y`). |
| `farthestPairDummy` | Força bruta `O(n²)` — referência de validação. |
| `computeConvexHull` | Casca convexa por *monotone chain* (Andrew): ordena, remove duplicatas, monta casca inferior e superior. |
| `farthestPairAntipodal` | Reduz à casca e aplica *rotating calipers* sobre os pares antipodais. |
| `main` | Define os pontos, imprime-os e roda os dois métodos. |

Observação: `farthestPairAntipodal` **reordena o vetor de entrada** (via `qsort` dentro de `computeConvexHull`). Por isso o método ingênuo é executado antes, sobre a ordem original.

### Pipeline do método eficiente

```mermaid
flowchart LR
    A[Conjunto de n pontos] --> B[Ordena por x, depois y]
    B --> C[Remove duplicatas]
    C --> D[Casca inferior<br/>esquerda -> direita]
    D --> E[Casca superior<br/>direita -> esquerda]
    E --> F[Polígono convexo<br/>h vértices]
    F --> G[Rotating calipers<br/>pares antipodais]
    G --> H[Par mais distante<br/>= diâmetro]
```

| Etapa | Custo |
| --- | --- |
| Ordenação | `O(n log n)` |
| Construção da casca | `O(n)` |
| Rotating calipers | `O(h)`, com `h ≤ n` |
| **Total** | **`O(n log n)`** |

## Relatório técnico

O repositório inclui o relatório completo em PDF — [`Relatório_AEDSII_Distância_Máxima_Entre_Dois_Pontos.pdf`](./Relat%C3%B3rio_AEDSII_Dist%C3%A2ncia_M%C3%A1xima_Entre_Dois_Pontos.pdf) — com pseudocódigo das duas soluções, a fundamentação geométrica (produto vetorial, orientação, pares antipodais) e a análise de complexidade:

| Método | Tempo | Espaço extra |
| --- | --- | --- |
| Força bruta (`Dummy`) | `Θ(n²)` | `Θ(1)` |
| Casca convexa + rotating calipers | `Θ(n log n)` | `Θ(n)` |

O relatório traz ainda um experimento com entradas de até `n = 8000` pontos, em que a contagem de iterações medida acompanha as curvas teóricas `C·n²` e `C·n log n`.

### Referências (do relatório)

- LEVITIN, A. *Introduction to the Design and Analysis of Algorithms*. 2ª ed. Pearson, 2007.
- DE BERG, M. et al. *Computational Geometry: Algorithms and Applications*. 3ª ed. Springer, 2008.
- PREPARATA, F. P.; SHAMOS, M. I. *Computational Geometry: An Introduction*. Springer, 1985.
