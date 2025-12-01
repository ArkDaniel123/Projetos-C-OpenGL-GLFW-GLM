// esfera_textura.cpp
// Para compilar:
// g++ esfera_textura.cpp -o esfera_textura.exe -lfreeglut -lopengl32 -lglu32 -static
// .\esfera_textura.exe

#include <GL/freeglut.h>
#include <cmath>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <iostream>

GLuint textura = 0;
float angulo = 0.0f;
const int segments = 32;

// Função para carregar textura usando stb_image
bool carregarTextura(const char* caminho) {
    printf("Tentando carregar: %s\n", caminho);

    FILE* f = fopen(caminho, "rb");
    if (f) {
        printf("Arquivo encontrado!\n");
        fclose(f);
    } else {
        printf("Arquivo NAO encontrado!\n");
        return false;
    }

    int largura, altura, canais;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* img = stbi_load(caminho, &largura, &altura, &canais, 4);

    if (!img) {
        printf("✗ Erro ao carregar imagem: %s\n", caminho);
        printf("Erro: %s\n", stbi_failure_reason());
        return false;
    }

    if (textura != 0)
        glDeleteTextures(1, &textura);

    glGenTextures(1, &textura);
    glBindTexture(GL_TEXTURE_2D, textura);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA,
                 largura, altura, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, img);

    stbi_image_free(img);

    printf("✓ Textura carregada: %s (%dx%d, %d canais)\n", caminho, largura, altura, canais);
    return true;
}

// Inicialização do OpenGL
void inicializar() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glClearColor(0.05f, 0.05f, 0.1f, 1.0f);

    if (!carregarTextura("terra2.jpg")) {
        std::cout << "Erro ao carregar textura! Continuando sem textura." << std::endl;
    }
}

// Função CORRIGIDA para desenhar esfera sem buracos
void desenharEsfera(float raio, int slices, int stacks) {
    glBindTexture(GL_TEXTURE_2D, textura);
    
    for (int i = 0; i < stacks; i++) {
        float phi1 = M_PI * ((float)i / stacks - 0.5f);       // -π/2 a π/2
        float phi2 = M_PI * ((float)(i + 1) / stacks - 0.5f); // -π/2 a π/2
        
        glBegin(GL_QUAD_STRIP);
        
        for (int j = 0; j <= slices; j++) {
            float theta = 2 * M_PI * (float)j / slices; // 0 a 2π
            
            // Coordenadas de textura - CORRIGIDAS
            float s = (float)j / slices;
            float t1 = 1.0f - (float)i / stacks;     // Invertido para corrigir orientação
            float t2 = 1.0f - (float)(i + 1) / stacks;
            
            // Vértice na stack atual
            float x1 = raio * cos(phi1) * cos(theta);
            float y1 = raio * cos(phi1) * sin(theta);
            float z1 = raio * sin(phi1);
            
            glTexCoord2f(s, t1);
            glVertex3f(x1, y1, z1);
            
            // Vértice na próxima stack
            float x2 = raio * cos(phi2) * cos(theta);
            float y2 = raio * cos(phi2) * sin(theta);
            float z2 = raio * sin(phi2);
            
            glTexCoord2f(s, t2);
            glVertex3f(x2, y2, z2);
        }
        glEnd();
    }
}

// Versão ALTERNATIVA se ainda tiver buraco
void desenharEsferaAlternativa(float raio, int slices, int stacks) {
    glBindTexture(GL_TEXTURE_2D, textura);
    
    // Desenha cada "fatia" da esfera
    for (int i = 0; i < stacks; i++) {
        float v1 = (float)i / stacks;         // 0 a 1
        float v2 = (float)(i + 1) / stacks;   // 0 a 1
        
        float phi1 = v1 * M_PI - M_PI/2;      // -π/2 a π/2
        float phi2 = v2 * M_PI - M_PI/2;      // -π/2 a π/2
        
        glBegin(GL_QUAD_STRIP);
        
        for (int j = 0; j <= slices; j++) {
            float u = (float)j / slices;      // 0 a 1
            float theta = u * 2 * M_PI;       // 0 a 2π
            
            // Primeiro vértice (stack atual)
            float x1 = raio * cos(phi1) * cos(theta);
            float y1 = raio * cos(phi1) * sin(theta);
            float z1 = raio * sin(phi1);
            
            // Segundo vértice (próxima stack)
            float x2 = raio * cos(phi2) * cos(theta);
            float y2 = raio * cos(phi2) * sin(theta);
            float z2 = raio * sin(phi2);
            
            // Coordenadas de textura - versão alternativa
            glTexCoord2f(u, 1.0f - v1);
            glVertex3f(x1, y1, z1);
            
            glTexCoord2f(u, 1.0f - v2);
            glVertex3f(x2, y2, z2);
        }
        glEnd();
    }
}

// Versão SIMPLES para debug - sem textura
void desenharEsferaSolida(float raio, int slices, int stacks) {
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.2f, 0.6f, 1.0f); // Azul para debug
    
    for (int i = 0; i < stacks; i++) {
        float phi1 = M_PI * ((float)i / stacks - 0.5f);
        float phi2 = M_PI * ((float)(i + 1) / stacks - 0.5f);
        
        glBegin(GL_QUAD_STRIP);
        
        for (int j = 0; j <= slices; j++) {
            float theta = 2 * M_PI * (float)j / slices;
            
            float x1 = raio * cos(phi1) * cos(theta);
            float y1 = raio * cos(phi1) * sin(theta);
            float z1 = raio * sin(phi1);
            glVertex3f(x1, y1, z1);
            
            float x2 = raio * cos(phi2) * cos(theta);
            float y2 = raio * cos(phi2) * sin(theta);
            float z2 = raio * sin(phi2);
            glVertex3f(x2, y2, z2);
        }
        glEnd();
    }
    
    glEnable(GL_TEXTURE_2D);
    glColor3f(1.0f, 1.0f, 1.0f); // Volta para branco
}

// Função de desenho
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    glTranslatef(0, 0, -5);
    glRotatef(angulo, 0.3f, 0.5f, 0.1f);

    // Tente uma dessas funções:
    desenharEsfera(2.0f, 50, 50);           // Versão principal

    glutSwapBuffers();
}

// Função de animação
void animar(int value) {
    angulo += 2.0f;
    if (angulo > 360) angulo -= 360;
    
    glutPostRedisplay();
    glutTimerFunc(16, animar, 0);
}

// Redimensionamento da janela
void reshape(int w, int h) {
    if (h == 0) h = 1;
    float proporcao = (float)w / (float)h;

    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(50, proporcao, 1, 100); 
    glMatrixMode(GL_MODELVIEW);
}

// Função principal
int main(int argc, char** argv) {
    char buffer[512];
    GetCurrentDirectoryA(sizeof(buffer), buffer);
    printf("Executável rodando em: %s\n", buffer);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Esfera Texturizada - Terra Corrigida");

    inicializar();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, animar, 0);

    printf("Controles:\n");
    printf("- Feche a janela para sair\n");
    printf("- Se ainda tiver buraco, tente as diferentes versões no código\n");

    glutMainLoop();
    return 0;
}