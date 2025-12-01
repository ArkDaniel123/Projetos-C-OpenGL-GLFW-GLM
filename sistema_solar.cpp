// // Para Atualizar o código:
// // g++ sistema_solar.cpp -o sistema_solar.exe -lfreeglut -lopengl32 -lglu32 | Vai atualizar seu arquivo EXE
// // .\sistema_solar.exe | Vai executar o programa

// sistema_solar.cpp
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <GL/freeglut.h>
#include <vector>
#include <string>
#include <iostream>
#include <cmath>

// ==== CAMERA VIA MOUSE ====
float camYaw   = 90.0f;   // rotação horizontal
float camPitch = -20.0f;  // rotação vertical
float camDist  = 12.0f;   // distância da câmera
int mouseLastX = 0;
int mouseLastY = 0;
bool mouseLeftDown  = false;
bool mouseRightDown = false;

// --------- STRUCTS -------------
struct Lua {
    float distancia;   // distância do planeta
    float raio;        // tamanho da lua
    float velOrbita;   // velocidade da lua
    float angulo = 0;  // ângulo atual
};

struct Planeta {
    std::string nome;
    float raio = 0.3f;         // tamanho do planeta
    float distancia = 2.5f;    // distância do sol
    float velOrbita = 0.5f;    // velocidade da órbita (graus por tick)
    float velRotacao = 1.0f;   // velocidade de rotação (graus por tick)
    float inclinacao = 0.0f;   // inclinação da órbita (graus)
    float corR = 0.8f, corG = 0.8f, corB = 0.8f;

    bool temAneis = false;

    // ângulos necessários para animação
    float anguloOrbit = 0.0f;
    float anguloRotacao = 0.0f;

    std::vector<Lua> luas;     // lista de luas do planeta
    GLuint textura = 0;        // 0 = sem textura
};

// --------- VARIÁVEIS GLOBAIS -------------
std::vector<Planeta> planetas;
float angCamera = 0.0f;

// --------- PROTÓTIPOS (se funções estiverem abaixo do uso) -------------
void desenharAneis(float raioInterno, float raioExterno);
void desenharLua(const Lua& l);
void desenharGlow(float tamanhoBase);
GLuint carregarTexturaSTB(const char* caminho);

// --------- TEXTURA -------------

GLuint carregarTextura(const char* caminho) {
    int largura, altura, canais;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* dados = stbi_load(caminho, &largura, &altura, &canais, 4);
    if (!dados) {
        std::cout << "ERRO: Não foi possível carregar a textura: " << caminho << std::endl;
        return 0;
    }

    GLuint tex;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, largura, altura, 0, GL_RGBA, GL_UNSIGNED_BYTE, dados);
    gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGBA, largura, altura, GL_RGBA, GL_UNSIGNED_BYTE, dados);

    stbi_image_free(dados);
    std::cout << "Textura carregada: " << caminho << std::endl;
    return tex;
}

// --------- CRIAR PLANETAS -------------
void criarPlanetas() {
    planetas.clear();

    Planeta mercurio;
    mercurio.nome = "Mercurio";
    mercurio.raio = 0.15f;
    mercurio.distancia = 3.0f;
    mercurio.velOrbita = 2.0f;
    mercurio.velRotacao = 0.5f;
    mercurio.inclinacao = 7.0f;
    mercurio.corR = 0.6f; mercurio.corG = 0.6f; mercurio.corB = 0.6f;
    mercurio.textura = carregarTextura("texturas/mercurio.jpg"); 
    planetas.push_back(mercurio);

    Planeta venus;
    venus.nome = "Venus";
    venus.raio = 0.25f;
    venus.distancia = 4.0f;
    venus.velOrbita = 1.5f;
    venus.velRotacao = 0.2f;
    venus.inclinacao = 3.4f;
    venus.corR = 0.9f; venus.corG = 0.8f; venus.corB = 0.6f;
    venus.textura = carregarTextura("texturas/venus.jpg"); 
    planetas.push_back(venus);

    // Terra
    Planeta terra;
    terra.nome = "Terra";
    terra.raio = 0.35f;
    terra.distancia = 5.0f;
    terra.velOrbita = 1.0f;
    terra.velRotacao = 1.0f;
    terra.textura = carregarTextura("texturas/terra2.jpg");     // ou terra2.jpg
    terra.luas.push_back({0.6f, 0.10f, 2.0f, 0});
    planetas.push_back(terra);

    Planeta marte;
    marte.nome = "Marte";
    marte.raio = 0.22f;
    marte.distancia = 6.0f;
    marte.velOrbita = 0.8f;
    marte.velRotacao = 0.8f;
    marte.inclinacao = 1.85f;
    marte.corR = 0.9f; marte.corG = 0.45f; marte.corB = 0.3f;
    marte.textura = carregarTextura("marte/terra.jpg"); 
    planetas.push_back(marte);

    Planeta jupiter;
    jupiter.nome = "Jupiter";
    jupiter.raio = 0.7f;
    jupiter.distancia = 7.0f;
    jupiter.velOrbita = 0.5f;
    jupiter.velRotacao = 1.8f;
    jupiter.inclinacao = 1.3f;
    jupiter.corR = 0.9f; jupiter.corG = 0.7f; jupiter.corB = 0.5f;
    jupiter.textura = carregarTextura("jupiter/terra.jpg"); 
    planetas.push_back(jupiter);

    Planeta saturno;
    saturno.nome = "Saturno";
    saturno.raio = 0.55f;
    saturno.distancia = 8.0f;
    saturno.velOrbita = 0.3f;
    saturno.velRotacao = 1.5f;
    saturno.inclinacao = 2.48f;
    saturno.corR = 0.95f; saturno.corG = 0.85f; saturno.corB = 0.6f;
    saturno.temAneis = true;
    saturno.textura = carregarTextura("texturas/saturno.jpg"); 
    planetas.push_back(saturno);

    Planeta urano;
    urano.nome = "Urano";
    urano.raio = 0.5f;
    urano.distancia = 9.0f;
    urano.velOrbita = 0.2f;
    urano.velRotacao = 1.2f;
    urano.inclinacao = 0.77f;
    urano.corR = 0.6f; urano.corG = 0.8f; urano.corB = 0.9f;
    urano.textura = carregarTextura("texturas/urano.jpg"); 
    planetas.push_back(urano);

    Planeta netuno;
    netuno.nome = "Netuno";
    netuno.raio = 0.45f;
    netuno.distancia = 10.0f;
    netuno.velOrbita = 0.15f;
    netuno.velRotacao = 1.1f;
    netuno.inclinacao = 1.77f;
    netuno.corR = 0.3f; netuno.corG = 0.45f; netuno.corB = 0.9f;
    netuno.textura = carregarTextura("netuno/terra.jpg"); 
    planetas.push_back(netuno);
}

// --------- DESENHAR LUAS -------------
void desenharLua(const Lua& l) {
    glPushMatrix();
    glRotatef(l.angulo, 0, 1, 0);
    glTranslatef(l.distancia, 0, 0);
    glColor3f(0.8f, 0.8f, 0.75f);
    glutSolidSphere(l.raio, 16, 16);
    glPopMatrix();
}

// --------- DESENHAR ANÉIS -------------
void desenharAneis(float raioInterno, float raioExterno) {
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glColor4f(0.85f, 0.8f, 0.6f, 0.35f);

    glBegin(GL_TRIANGLE_STRIP);
    const int SEG = 200;
    for (int i = 0; i <= SEG; i++) {
        float ang = i * 2.0f * M_PI / SEG;
        float x = cos(ang);
        float z = sin(ang);
        glVertex3f(x * raioInterno, 0.0f, z * raioInterno);
        glVertex3f(x * raioExterno, 0.0f, z * raioExterno);
    }
    glEnd();

    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}


//---------ANÉIS DE SATURNO--------------

GLuint texturaAneisSaturno = 0;

void carregarTexturaAneis() {
    texturaAneisSaturno = carregarTextura("texturas/anelsaturno.jpg");
}

void desenharAneisTexturizados(float raioInterno, float raioExterno) {
    if (texturaAneisSaturno == 0) {
        // fallback: desenha os anéis antigos se a textura não carregou
        desenharAneis(raioInterno, raioExterno);
        return;
    }

    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texturaAneisSaturno);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE); // importante pra transparência funcionar direito

    const int SEG = 180;
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= SEG; i++) {
        float ang = i * 2.0f * M_PI / SEG;
        float c = cos(ang);
        float s = sin(ang);

        // coordenadas de textura: o centro da imagem é o interno, borda é o externo
        float texCoord = (float)i / SEG;

        glTexCoord2f(texCoord, 0.0f);
        glVertex3f(c * raioInterno, 0.0f, s * raioInterno);

        glTexCoord2f(texCoord, 1.0f);
        glVertex3f(c * raioExterno, 0.0f, s * raioExterno);
    }
    glEnd();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
}

void desenharEsferaTexturizada(float raio, GLuint texturaID, int slices = 80, int stacks = 80) {
    if (texturaID != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaID);
    } else {
        glDisable(GL_TEXTURE_2D);
    }

    for (int i = 0; i < stacks; ++i) {
        float lat0 = M_PI * (-0.5f + (float)i / stacks);
        float z0   = sin(lat0) * raio;
        float zr0  = cos(lat0) * raio;

        float lat1 = M_PI * (-0.5f + (float)(i + 1) / stacks);
        float z1   = sin(lat1) * raio;
        float zr1  = cos(lat1) * raio;

        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= slices; ++j) {
            float lng = 2.0f * M_PI * j / slices;
            float x = cos(lng);
            float y = sin(lng);

            // segundo vértice da faixa (de baixo pra cima)
            glTexCoord2f((float)j / slices, (float)(i + 1) / stacks);
            glVertex3f(x * zr1, y * zr1, z1);

            // primeiro vértice da faixa
            glTexCoord2f((float)j / slices, (float)i / stacks);
            glVertex3f(x * zr0, y * zr0, z0);
        }
        glEnd();
    }

    if (texturaID != 0) {
        glDisable(GL_TEXTURE_2D);
    }
}


// --------- GLOW DO SOL (duas camadas) -------------

void desenharGlow(float tamanhoBase) {
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);

    glColor4f(1.0f, 0.8f, 0.3f, 0.12f);
    glutSolidSphere(tamanhoBase * 1.25f, 60, 60);

    glColor4f(1.0f, 0.6f, 0.2f, 0.04f);
    glutSolidSphere(tamanhoBase * 1.6f, 60, 60);

    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

// --------- DESENHAR ÓRBITA (com inclinação) -------------
void desenharOrbita(float raio, float inclinacaoGraus) {
    glDisable(GL_LIGHTING);
    glColor3f(0.45f, 0.45f, 0.45f);
    glPushMatrix();
        glRotatef(inclinacaoGraus, 1.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        const int SEG = 200;
        for (int i = 0; i < SEG; ++i) {
            float ang = i * 2.0f * M_PI / SEG;
            glVertex3f(cos(ang) * raio, 0.0f, sin(ang) * raio);
        }
        glEnd();
    glPopMatrix();
    glEnable(GL_LIGHTING);
}

// --------- DESENHAR PLANETA -------------
void desenharPlaneta(const Planeta& p) {
    glPushMatrix();

    // aplica inclinação da órbita (para que a órbita inclinada afete a posição)
    // nota: para inclinar a órbita em relação ao plano XZ, rotacionamos em X
    glRotatef(p.inclinacao, 1.0f, 0.0f, 0.0f);

    // órbita (revolução) -> move ao redor do sol
    glRotatef(p.anguloOrbit, 0.0f, 1.0f, 0.0f);

    // translação radial
    glTranslatef(p.distancia, 0.0f, 0.0f);

    // rotação própria
    glRotatef(p.anguloRotacao, 0.0f, 1.0f, 0.0f);

    // aplicar material e cor
    GLfloat mat_ambient[]  = {0.3f * p.corR, 0.3f * p.corG, 0.3f * p.corB, 1.0f};
    GLfloat mat_diffuse[]  = {p.corR, p.corG, p.corB, 1.0f};
    GLfloat mat_specular[] = {0.3f, 0.3f, 0.3f, 1.0f};
    GLfloat mat_shiny[]    = {16.0f};
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shiny);

    // planeta
    if (p.textura != 0) {
    desenharEsferaTexturizada(p.raio, p.textura, 80, 80);
    } else {
    // Se não tem textura, desenha com cor sólida
    glDisable(GL_TEXTURE_2D);
    glColor3f(p.corR, p.corG, p.corB);
    glutSolidSphere(p.raio, 40, 40);
    glEnable(GL_TEXTURE_2D);
    }

    // anéis (se houver) - desenhados no mesmo sistema de coordenadas do planeta
    if (p.temAneis) {
        glPushMatrix();
        glRotatef(25.0f, 1, 0, 0); // inclinação dos anéis
        desenharAneisTexturizados(p.raio * 1.4f, p.raio * 2.8f); //Textura
        glPopMatrix();
    }

    // luas (orbitam ao redor do planeta)
    for (const auto& l : p.luas) {
        glPushMatrix();
            // rotaciona e traduz para posição da lua
            glRotatef(l.angulo, 0, 1, 0);
            glTranslatef(l.distancia, 0, 0);
            glColor3f(0.9f, 0.9f, 0.85f);
            glutSolidSphere(l.raio, 16, 16);
        glPopMatrix();
    }

    glPopMatrix();
}

// ---- AURORA BOREAL ----
struct Aurora {
    float rotacao = 0.0f;     // gira devagar
    float velocidade = 0.04f; // quão rápido gira
};

Aurora aurora;

// Função que desenha a aurora boreal ao fundo
void desenharAurora() {
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);           // blend aditivo = glow bonito
    glDepthMask(GL_FALSE);                       // não escreve no depth (fica atrás de tudo)

    glPushMatrix();
    glRotatef(aurora.rotacao, 0.0f, 1.0f, 0.0f); // gira lentamente

    const float raio = 140.0f;
    const float altura = 100.0f;       // altura total da cortina
    const int segmentos = 120;         // quanto mais, mais suave
    const int ondas = 6;               // quantidade de “dobras” da cortina

    for (int i = 0; i < segmentos; i++) {
        float ang1 = (float)i / segmentos * 2.0f * M_PI;
        float ang2 = (float)(i + 1) / segmentos * 2.0f * M_PI;

        glBegin(GL_QUAD_STRIP);
        for (float h = -altura/2; h <= altura/2; h += 4.0f) {
            float offset1 = sin(ang1 * ondas + aurora.rotacao * 0.02f) * 12.0f;
            float offset2 = sin(ang2 * ondas + aurora.rotacao * 0.02f) * 12.0f;

            float y = h + sin(h * 0.03f + aurora.rotacao * 0.05f) * 12.0f; // ondulação vertical

            // Cor que varia com a altura (verde embaixo → roxo/rosa em cima)
            float t = (h + altura/2) / altura; // 0 a 1
            float r = 0.4f + 0.6f * sin(t * M_PI);           // um pouco de vermelho/rosa no topo
            float g = 0.7f + 0.3f * cos(t * M_PI * 2);        // verde forte
            float b = 0.5f + 0.5f * sin(t * M_PI * 1.5f);     // azul/roxo
            float alpha = 0.4f * (1.0f - fabs(h) / (altura/2)); // mais forte no centro

            glColor4f(r * 0.5f, g, b * 0.8f, alpha);

            glVertex3f(cos(ang1) * (raio + offset1), y, sin(ang1) * (raio + offset1));
            glVertex3f(cos(ang2) * (raio + offset2), y, sin(ang2) * (raio + offset2));
        }
        glEnd();
    }

    glPopMatrix();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}


// ===================== NEBULOSAS=====================

const int NUM_NEBULAS = 35;           // menos quantidade, mas cada uma muito mais rica
struct Nebula {
    float x, y, z;
    float size;
    float rotX, rotY, rotZ;            // rotação individual (para não ficarem todas planas)
    float r, g, b;
    float intensity;                   // brilho central
};

Nebula nebulas[NUM_NEBULAS];
bool nebulasCriadas = false;

void gerarNebulosas() {
    srand(42); // seed fixo para sempre gerar o mesmo visual lindo
    for (int i = 0; i < NUM_NEBULAS; i++) {
        // Distribui em uma esfera gigante
        float theta = (rand() % 3600) / 10.0f * M_PI / 180.0f;
        float phi   = acos(1.0f - 2.0f * (rand() % 1000) / 1000.0f); // distribuição uniforme na esfera
        float radius = 120.0f + (rand() % 60);

        nebulas[i].x = radius * sin(phi) * cos(theta);
        nebulas[i].y = radius * cos(phi) + (rand()%40 - 20); // leve offset vertical
        nebulas[i].z = radius * sin(phi) * sin(theta);

        nebulas[i].size = 30.0f + (rand() % 70); // tamanhos bem variados
        nebulas[i].rotX = rand() % 360;
        nebulas[i].rotY = rand() % 360;
        nebulas[i].rotZ = rand() % 360;
        nebulas[i].intensity = 0.6f + (rand()%40)/100.0f;

        // Paleta de cores realistas de nebulosas (roxo, rosa, azul-ciano, verde-esmeralda)
        int palette = rand() % 5;
        switch(palette) {
            case 0: nebulas[i].r = 0.6f; nebulas[i].g = 0.2f; nebulas[i].b = 0.9f; break; // roxo
            case 1: nebulas[i].r = 0.9f; nebulas[i].g = 0.3f; nebulas[i].b = 0.7f; break; // magenta/rosa
            case 2: nebulas[i].r = 0.2f; nebulas[i].g = 0.7f; nebulas[i].b = 0.9f; break; // ciano
            case 3: nebulas[i].r = 0.3f; nebulas[i].g = 0.8f; nebulas[i].b = 0.6f; break; // verde-esmeralda
            default:nebulas[i].r = 0.8f; nebulas[i].g = 0.5f; nebulas[i].b = 0.9f; break; // rosa-púrpura
        }
    }
    nebulasCriadas = true;
}

// Nuvem com várias camadas suaves + brilho interno
void desenharNebulaBonita(const Nebula& n) {
    glPushMatrix();
    glTranslatef(n.x, n.y, n.z);
    glRotatef(n.rotX, 1, 0, 0);
    glRotatef(n.rotY, 0, 1, 0);
    glRotatef(n.rotZ, 0, 0, 1);

    float s = n.size;

    // Camada 1 – núcleo brilhante (blend aditivo)
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glColor4f(n.r * 1.3f, n.g * 1.3f, n.b * 1.3f, 0.4f);
    glutSolidSphere(s * 0.25f, 20, 20);

    // Camada 2 – nuvem média (muito suave)
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    for (int layer = 0; layer < 5; layer++) {
        float escala = 0.4f + layer * 0.15f;
        float alpha = (0.9f - layer * 0.15f) * n.intensity * 0.25f;
        glColor4f(n.r, n.g, n.b, alpha);

        glPushMatrix();
        glScalef(escala, escala * 0.7f, escala); // deixa um pouco achatada
        glutSolidSphere(s, 30, 30);
        glPopMatrix();
    }

    // Camada 3 – filamentos aleatórios (efeito orgânico)
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(n.r * 0.8f, n.g * 0.8f, n.b * 0.8f, 0.0f);
    glVertex3f(0,0,0);
    for (int i = 0; i <= 32; i++) {
        float ang = i * M_PI * 2.0f / 32.0f + glutGet(GLUT_ELAPSED_TIME)*0.00005f;
        float r = s * (0.8f + 0.3f * sin(ang * 6.0f));
        float h = s * 0.3f * sin(ang * 4.0f);
        float alpha = 0.15f * n.intensity;
        glColor4f(n.r * 1.1f, n.g * 1.1f, n.b * 1.1f, alpha);
        glVertex3f(cos(ang)*r, h, sin(ang)*r);
    }
    glEnd();

    glPopMatrix();
}

void drawNebulas() {
    if (!nebulasCriadas) gerarNebulosas();

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);

    // Primeiro núcleo brilhante (aditivo)
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    for (int i = 0; i < NUM_NEBULAS; i++) {
        desenharNebulaBonita(nebulas[i]);
    }

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

// Função que deixa um aspecto de profundidade ----
void drawRotatingStarField() {
    glDisable(GL_DEPTH_TEST);
    glPushMatrix();

    float t = glutGet(GLUT_ELAPSED_TIME) * 0.00003f;
    glRotatef(t * 50.0f, 0, 1, 0);

    glPointSize(1.8f);
    glColor4f(1, 1, 1, 0.7f);

    glBegin(GL_POINTS);
    for (int i = 0; i < 300; i++) {
        float ang = (rand() % 360) * 3.14f / 180;
        float dist = 30 + rand() % 10;
        float x = cos(ang) * dist;
        float y = ((rand() % 100) - 50) / 10.0f;
        float z = sin(ang) * dist;
        glVertex3f(x, y, z);
    }
    glEnd();
    glPopMatrix();
    glEnable(GL_DEPTH_TEST);
}


// Desenhar estrelas distantes
void drawStars() {
    glDisable(GL_DEPTH_TEST);
    glPointSize(1.5f);
    glColor4f(1.0f, 1.0f, 1.0f, 0.8f);
    
    srand(52);
    glBegin(GL_POINTS);
    for (int i = 0; i < 600; i++) {
        float x = ((rand() % 200) - 100) / 4.0f;
        float y = ((rand() % 200) - 100) / 4.0f;
        float z = ((rand() % 200) - 100) / 4.0f;
        float dist = sqrt(x*x + y*y + z*z);
        if (dist > 20.0f && dist < 40.0f) {
            glVertex3f(x, y, z);
        }
    }
    glEnd();
    
    glEnable(GL_DEPTH_TEST);
}
  
//-----------------------------------------------
// ----------------- DISPLAY --------------------
//-----------------------------------------------

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // ==== CÂMERA COM MOUSE ====
    float radYaw   = camYaw   * 3.14159f / 180.0f;
    float radPitch = camPitch * 3.14159f / 180.0f;
    float camX = camDist * cos(radPitch) * sin(radYaw);
    float camY = camDist * sin(radPitch);
    float camZ = camDist * cos(radPitch) * cos(radYaw);
    gluLookAt(camX, camY, camZ, 0, 0, 0, 0, 1, 0);


    //-----DESENHAR ESTRELAS-----
    drawStars();
    glDisable(GL_DEPTH_TEST);
    glBlendFunc(GL_ONE, GL_ONE);
    glColor4f(0.03f, 0.02f, 0.08f, 1.0f); // leve tom roxo-azulado no fundo todo
    glutSolidSphere(400, 20, 20);        // volume gigante quase invisível que dá “névoa cósmica”
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Desenha Nebulosas ao fundo
    drawNebulas();
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);


    // <<< AURORA BOREAL
    desenharAurora();
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);


    // Função que deixa uma impressão de fundo ao sistema
    drawRotatingStarField();

    // luz do sol (posicionada no centro)
    GLfloat luzPosicao[]  = {0.0f, 0.0f, 0.0f, 3.0f};
    GLfloat luzDifusa[]   = {1.0f, 1.0f, 0.95f, 1.0f};
    GLfloat luzEspecular[]= {2.0f, 1.0f, 0.9f, 2.0f};
    GLfloat luzAmbiente[] = {0.08f, 0.07f, 0.06f, 2.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, luzPosicao);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  luzDifusa);
    glLightfv(GL_LIGHT0, GL_SPECULAR, luzEspecular);
    glLightfv(GL_LIGHT0, GL_AMBIENT,  luzAmbiente);

    // Sol (desligamos lighting para desenhar o disco brilhante)
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    //glDisable(GL_LIGHTING);
    // glColor3f(1.0f, 0.95f, 0.2f);
    // glutSolidSphere(1.4f, 50, 50);
    // glEnable(GL_LIGHTING);
    // glPopAttrib();
    // // glow do sol (duas camadas)
    // desenharGlow(1.0f);

        // === SOL  ===
    glDisable(GL_LIGHTING);

    // Núcleo bem amarelo intenso
    glColor3f(1.0f, 0.92f, 0.65f);   
    glutSolidSphere(1.42f, 60, 60);

    // Camada externa alaranjada (transição suave)
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE);          // aditivo = brilho forte
    
    glColor4f(1.0f, 0.75f, 0.3f, 0.4f);
    glutSolidSphere(1.55f, 50, 50);

    glColor4f(1.0f, 0.5f, 0.1f, 0.25f);
    glutSolidSphere(1.75f, 40, 40);

    // Glow externo bem grande e dourado
    glColor4f(1.0f, 0.8f, 0.3f, 0.15f);
    glutSolidSphere(2.0f, 20, 20);

    glColor4f(1.0f, 0.6f, 0.2f, 0.08f);
    glutSolidSphere(2.0f, 20, 20);

    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);

    // desenhar órbitas (com inclinação)
    for (const auto& p : planetas) {
        desenharOrbita(p.distancia, p.inclinacao);
    }

    // senhar planetas
    for (const auto& p : planetas) {
        desenharPlaneta(p);
    }

    glutSwapBuffers();
}


//-----Mouse Boton-------//
void mouseButton(int button, int state, int x, int y) {
    mouseLastX = x;
    mouseLastY = y;

    if (button == GLUT_LEFT_BUTTON)
        mouseLeftDown = (state == GLUT_DOWN);

    if (button == GLUT_RIGHT_BUTTON)
        mouseRightDown = (state == GLUT_DOWN);
}

void mouseMotion(int x, int y) {
    int dx = x - mouseLastX;
    int dy = y - mouseLastY;

    mouseLastX = x;
    mouseLastY = y;

    if (mouseLeftDown) {
        camYaw   += dx * 0.3f;
        camPitch += dy * 0.3f;

        if (camPitch > 89) camPitch = 89;
        if (camPitch < -89) camPitch = -89;
    }

    glutPostRedisplay();
}

void mouseWheelButton(int button, int dir, int x, int y) {
    if (dir > 0) camDist -= 0.5f;
    if (dir < 0) camDist += 0.5f;

    if (camDist < 3)  camDist = 3;
    if (camDist > 40) camDist = 40;

    glutPostRedisplay();
}


// --------- ATUALIZAÇÃO (apenas atualiza ângulos — sem desenhar) -------------
void atualizar(int v) {
    // atualiza planetas e luas
    for (auto& p : planetas) {
        p.anguloOrbit += p.velOrbita;       // revolução
        if (p.anguloOrbit > 360.0f) p.anguloOrbit -= 360.0f;

        p.anguloRotacao += p.velRotacao;    // rotação própria
        if (p.anguloRotacao > 360.0f) p.anguloRotacao -= 360.0f;

        // luas
        for (auto& l : p.luas) {
            l.angulo += l.velOrbita;
            if (l.angulo > 360.0f) l.angulo -= 360.0f;
        }
    }

    angCamera += 0.0025f;
    if (angCamera > 2.0f * M_PI) angCamera = 0.0f;

    aurora.rotacao += aurora.velocidade;
    if (aurora.rotacao > 360.0f) aurora.rotacao -= 360.0f;

    glutPostRedisplay();
    glutTimerFunc(16, atualizar, 0);
}

// --------- RESHAPE -------------
void reshape(int w, int h) {
    if (h==0) h = 1;
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (float)w/(float)h, 0.1f, 500.0f);
    glMatrixMode(GL_MODELVIEW);
}

// --------- INICIALIZAÇÃO -------------
void inicializar() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);
    glClearColor(0.02f, 0.02f, 0.06f, 1.0f);

    // --- ILUMINAÇÃO ---
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    // cria planetas
    criarPlanetas();
    //carregar aneis saturno
    carregarTexturaAneis();
}

// --------- MAIN -------------
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode( GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH );
    glutInitWindowSize(1000, 700);
    glutCreateWindow("Sistema Solar");
    inicializar();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(16, atualizar, 0);
    glutMouseFunc(mouseButton);
    glutMotionFunc(mouseMotion);
    glutMouseWheelFunc(mouseWheelButton);


    glutMainLoop();
    return 0;
}
