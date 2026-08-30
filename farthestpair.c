#include <stdio.h>
#include <stdlib.h>
#include <math.h>

//definição de uma estrutura para guardar os pontos
typedef struct 
{
    double x;
    double y;
} Point;

//função que determina o quadrado da distância entre dois pontos
double squaredDist(Point a, Point b){ 
    double dx = a.x - b.x;
    double dy = a.y - b.y;

    return dx*dx + dy*dy;
}

//função que faz o cálculo ingênuamente, para ser usada como base de comparação
double farthestPairDummy(Point * p, int n){
    if(n < 2) return 0.0;

    Point farthestPair[2] = {p[0], p[1]};
    double maxDist = squaredDist(p[0], p[1]);

    for(int i = 0; i<n; i++){
        for(int j = i+1; j<n; j++){
            double d = squaredDist(p[i], p[j]);
            if(d > maxDist){
                maxDist = d;
                farthestPair[0] = p[i];
                farthestPair[1] = p[j];
            }
        }
    }

    printf("O par de pontos mais distantes é: (%.2lf, %.2lf) - (%.2lf, %.2lf)", farthestPair[0].x, farthestPair[0].y, farthestPair[1].x, farthestPair[1].y);

    return sqrt(maxDist);
}

//MÉTODO DA CASCA CONVEXA + PARES ANTIPODAIS:

//função auxiliar que é chamada no Sort, para ordenar da esquerda para a direita (com a altura sendo o "desempate")
int cmpPoints(const void * a, const void * b){
    const Point * p = (const Point *)a;
    const Point * q = (const Point *)b;

    if(p->x < q->x) return -1;
    if(p->x > q->x) return 1;
    if(p->y < q->y) return -1;
    if(p->y > q->y) return 1;

    return 0; //caso os pontos sejam iguais
}

//Produto vetorial 2D, usado para computar se um ponto faz, ou não, parte da casca convexa
double cross(Point o, Point a, Point b){
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

//Função que computa a casca convexa do conjunto de pontos
int computeConvexHull (Point * points, int n, Point * hull){
    if(n <= 1){
        if(n == 1) hull[0] = points[0];
        return n;
    }

    qsort(points, n, sizeof(Point), cmpPoints);

    //fazendo a eliminação de duplicatas
    int totalPoints = 0;
    for(int i = 0; i < n; i++){
        if(totalPoints == 0 || points[i].x != points[totalPoints-1].x || points[i].y != points[totalPoints-1].y){
            points[totalPoints++] = points[i];
        }
    }

    if(totalPoints == 1){
        hull[0] = points[0];
        return totalPoints;
    }

    int hullSize = 0;

    //formando a casca inferior, percorrendo os pontos da esquerda para a direita
    for(int i = 0; i<totalPoints; i++){
        while(hullSize >= 2 && cross(hull[hullSize - 2], hull[hullSize - 1], points[i]) <= 0){
            hullSize--;     
        }
        hull[hullSize] = points[i];
        hullSize++;
    }

    //casca de cima, percorrendo no sentido contrário
    int base = hullSize + 1;
    for(int i = totalPoints-2; i>= 0; i--){
        while(hullSize >= base &&  cross(hull[hullSize-2], hull[hullSize-1], points[i]) <= 0){
            hullSize--;
        }
        hull[hullSize] = points[i];
        hullSize++;
    } 
    
    hullSize--;
    return hullSize;
}

//Função que calcula o par de pontos mais distantes usando: Casca convexa + Pares Antipodais
double farthestPairAntipodal(Point * points, int n){
    if (n<2) return 0.0; //caso só exista um ponto ou não exista pontos

    //hull precisa de 2*n de capacidade (pior caso, quando todos os pontos fazem parte da casca, e serão computados tanto na superior quanto na inferior)
    Point * hull = (Point *)malloc(2 * n * sizeof(Point));
    if(!hull) return 0.0;

    int hullSize = computeConvexHull(points, n, hull);

    if(hullSize < 2){
        free(hull);
        return 0.0;
    }

    //caso tenha apenas 2 pontos
    if(hullSize == 2){
        double squaredDistance = squaredDist(hull[0], hull[1]);
        printf("O par de pontos mais distantes é: (%.2lf, %.2lf) - (%.2lf, %.2lf)",
               hull[0].x, hull[0].y, hull[1].x, hull[1].y);
        free(hull);
        return sqrt(squaredDistance);
    }

    //Método Rotating Calipers (pares antipodais)
    int oppositeIndex = 1;

    while(cross(hull[hullSize - 1], hull[0], hull[(oppositeIndex + 1) % hullSize]) > cross(hull[hullSize - 1], hull[0], hull[oppositeIndex])){
        oppositeIndex = (oppositeIndex + 1) % hullSize;
    }

    Point bestA = hull[0];
    Point bestB = hull[oppositeIndex];
    double bestSquaredDistance = squaredDist(bestA, bestB);

    for(int i = 0; i<hullSize; i++){
        int nextIndex = (i+1) % hullSize;

        while(cross(hull[i], hull[nextIndex], hull[(oppositeIndex + 1) % hullSize]) > cross(hull[i], hull[nextIndex], hull[oppositeIndex])){
            oppositeIndex = (oppositeIndex + 1) % hullSize;
        }

        double candidate1SquaredDist = squaredDist(hull[i], hull[oppositeIndex]);
        if(candidate1SquaredDist > bestSquaredDistance){
            bestSquaredDistance = candidate1SquaredDist;
            bestA = hull[i];
            bestB = hull[oppositeIndex];
        } 

        double candidate2SquaredDist = squaredDist(hull[nextIndex], hull[oppositeIndex]);
        if(candidate2SquaredDist > bestSquaredDistance){
            bestSquaredDistance = candidate2SquaredDist;
            bestA = hull[nextIndex];
            bestB = hull[oppositeIndex];
        } 
    }

    printf("O par de pontos mais distantes é: (%.2lf, %.2lf) - (%.2lf, %.2lf)",
           bestA.x, bestA.y, bestB.x, bestB.y);

    free(hull);
    return sqrt(bestSquaredDistance);
}

int main(){
    Point pontos[10] = {
        {0, 0},   {10, 0},  {10, 5},  {0, 5},   // retângulo (casca)
        {2, 1},   {3, 4},   {7, 2},   {6, 4},   // internos
        {5, 1},   {8, 3}                    // internos
    };

    printf("Pontos:\n");
    for(int i = 0; i < 10; i++){
        printf("(%0.2lf, %0.2lf)%s", pontos[i].x, pontos[i].y, (i == 9 ? "\n\n" : ", "));
    }

    printf("Dummy: ");
    double distDummy = farthestPairDummy(pontos, 10);
    printf("\nDistancia (dummy): %.2lf\n\n", distDummy);

    // vai reordenar os pontos, mas você disse que tá ok
    printf("Casca + Antipodais: ");
    double distAnt = farthestPairAntipodal(pontos, 10);
    printf("\nDistancia (antipodais): %.2lf\n", distAnt);

    return 0;
}