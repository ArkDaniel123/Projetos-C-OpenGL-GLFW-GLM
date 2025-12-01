/*
 * BURACO NEGRO 3D
 * Compilar: g++ -o blackhole blackhole.cpp -lopengl32 -lglu32 -lfreeglut
 * Executar: ./blackhole.exe   
 */

#include <GL/glut.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <cmath>
#include <vector>
#include <cstdlib>
#include <ctime>

// Constantes
const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;
const float PI = 3.14159265359f;

// Câmera
float cameraAngleX = 45.0f;
float cameraAngleY = 20.0f;
float cameraDistance = 12.0f;
int lastMouseX = 0;
int lastMouseY = 0;
bool isMouseDown = false;

// Animação
float rotation = 0.0f;

// Estrutura para partículas do disco
struct DiskParticle {
    float angle;
    float radius;
    float height;
    float speed;
    float size;
    float brightness;
};

std::vector<DiskParticle> diskParticles;

// Inicializar partículas do disco
void initDiskParticles() {
    srand(time(NULL));
    
    // Disco principal - muito mais denso
    for (int i = 0; i < 2000; i++) {
        DiskParticle p;
        p.angle = (rand() % 3600) / 10.0f * PI / 180.0f;
        p.radius = 2.0f + (rand() % 800) / 100.0f;
        
        // Disco mais achatado
        float centerDist = fabs(p.radius - 4.5f);
        p.height = ((rand() % 100) - 50) / 1000.0f * (1.0f + centerDist / 3.0f);
        
        p.speed = 0.3f / (p.radius * 0.5f);
        p.size = 0.8f + (rand() % 40) / 100.0f;
        
        // Brilho muito mais intenso perto do centro
        float distFromCenter = fabs(p.radius - 3.5f);
        p.brightness = 1.5f / (1.0f + distFromCenter * 0.8f);
        if (p.brightness > 2.0f) p.brightness = 2.0f;
        
        diskParticles.push_back(p);
    }
}

// Obter cor baseada na distância (gradiente realista)
void getColorFromDistance(float dist, float brightness, float& r, float& g, float& b) {
    // Muito perto = branco intenso
    if (dist < 2.5f) {
        r = 1.0f * brightness;
        g = 1.0f * brightness;
        b = 0.95f * brightness;
    }
    // Próximo = amarelo brilhante
    else if (dist < 3.5f) {
        float t = (dist - 2.5f) / 1.0f;
        r = 1.0f * brightness;
        g = (1.0f - t * 0.2f) * brightness;
        b = (0.95f - t * 0.7f) * brightness;
    }
    // Médio = laranja
    else if (dist < 5.0f) {
        float t = (dist - 3.5f) / 1.5f;
        r = 1.0f * brightness;
        g = (0.8f - t * 0.3f) * brightness;
        b = (0.25f - t * 0.15f) * brightness;
    }
    // Longe = vermelho escuro
    else {
        float t = (dist - 5.0f) / 3.0f;
        if (t > 1.0f) t = 1.0f;
        r = (1.0f - t * 0.3f) * brightness;
        g = (0.5f - t * 0.4f) * brightness;
        b = (0.1f - t * 0.1f) * brightness;
    }
}

// Inicialização
void init() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glEnable(GL_POINT_SMOOTH);
    glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
    
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    
    initDiskParticles();
}

// Desenhar esfera (Event Horizon)
void drawSphere(float radius, int slices, int stacks) {
    GLUquadric* quad = gluNewQuadric();
    gluQuadricNormals(quad, GLU_SMOOTH);
    gluSphere(quad, radius, slices, stacks);
    gluDeleteQuadric(quad);
}

// Desenhar disco de acreção com efeito de lente gravitacional
void drawAccretionDisk() {
    glDisable(GL_DEPTH_TEST);
    
    for (const auto& p : diskParticles) {
        float currentAngle = p.angle + rotation * p.speed;
        float x = p.radius * cos(currentAngle);
        float z = p.radius * sin(currentAngle);
        float y = p.height;
        
        // Simular efeito de lente gravitacional (curvatura)
        float dist = sqrt(x*x + z*z);
        if (dist < 5.0f) {
            float lensing = (5.0f - dist) / 5.0f;
            y += lensing * 0.8f * sin(currentAngle * 2.0f);
        }
        
        // Obter cor baseada na distância
        float r, g, b;
        getColorFromDistance(p.radius, p.brightness, r, g, b);
        
        // Alpha baseado no brilho
        float alpha = p.brightness * 0.6f;
        if (alpha > 1.0f) alpha = 1.0f;
        
        glColor4f(r, g, b, alpha);
        
        float pointSize = p.size * p.brightness * 8.0f;
        if (pointSize < 1.0f) pointSize = 1.0f;
        if (pointSize > 15.0f) pointSize = 15.0f;
        
        glPointSize(pointSize);
        glBegin(GL_POINTS);
        glVertex3f(x, y, z);
        glEnd();
        
        // Partículas mais brilhantes têm halo
        if (p.brightness > 1.0f && p.radius < 4.0f) {
            glColor4f(r * 0.6f, g * 0.6f, b * 0.6f, alpha * 0.3f);
            glPointSize(pointSize * 2.0f);
            glBegin(GL_POINTS);
            glVertex3f(x, y, z);
            glEnd();
        }
    }
    
    glEnable(GL_DEPTH_TEST);
}

// Desenhar a sombra/silhueta do buraco negro
void drawBlackHole() {
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    
    // Event Horizon - esfera completamente negra
    glColor3f(0.0f, 0.0f, 0.0f);
    drawSphere(1.0f, 50, 50);
    
    glEnable(GL_BLEND);
}

// Desenhar brilho interno intenso
void drawInnerGlow() {
    glDisable(GL_DEPTH_TEST);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    
    // Múltiplas camadas de brilho
    for (float r = 1.5f; r < 3.0f; r += 0.1f) {
        float alpha = (3.0f - r) / 1.5f;
        alpha = alpha * alpha * 0.4f;
        
        // Cor branco-amarelada no centro
        float heat = (3.0f - r) / 1.5f;
        glColor4f(1.0f, 0.95f + heat * 0.05f, 0.7f + heat * 0.3f, alpha);
        
        glBegin(GL_TRIANGLE_FAN);
        glVertex3f(0, 0, 0);
        for (int i = 0; i <= 60; i++) {
            float angle = (i / 60.0f) * 2.0f * PI;
            float wobble = 0.1f * sin(angle * 3.0f + rotation * 3.0f);
            float x = (r + wobble) * cos(angle);
            float z = (r + wobble) * sin(angle);
            glVertex3f(x, 0, z);
        }
        glEnd();
    }
    
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_DEPTH_TEST);
}

// Desenhar estrelas distantes
void drawStars() {
    glDisable(GL_DEPTH_TEST);
    glPointSize(1.5f);
    glColor4f(1.0f, 1.0f, 1.0f, 0.8f);
    
    srand(42);
    glBegin(GL_POINTS);
    for (int i = 0; i < 300; i++) {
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

// Display
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    
    // Posicionar câmera
    float camX = cameraDistance * cos(cameraAngleY * PI / 180.0f) * sin(cameraAngleX * PI / 180.0f);
    float camY = cameraDistance * sin(cameraAngleY * PI / 180.0f);
    float camZ = cameraDistance * cos(cameraAngleY * PI / 180.0f) * cos(cameraAngleX * PI / 180.0f);
    
    gluLookAt(camX, camY, camZ,
              0.0f, 0.0f, 0.0f,
              0.0f, 1.0f, 0.0f);
    
    // Desenhar cena na ordem correta
    drawStars();
    drawInnerGlow();
    drawAccretionDisk();
    drawBlackHole();
    
    glutSwapBuffers();
}

// Reshape
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (float)w / (float)h, 0.1f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
}

// Timer para animação
void timer(int value) {
    rotation += 0.008f;
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

// Mouse motion
void mouseMotion(int x, int y) {
    if (isMouseDown) {
        int dx = x - lastMouseX;
        int dy = y - lastMouseY;
        
        cameraAngleX += dx * 0.5f;
        cameraAngleY += dy * 0.5f;
        
        if (cameraAngleY > 89.0f) cameraAngleY = 89.0f;
        if (cameraAngleY < -89.0f) cameraAngleY = -89.0f;
        
        lastMouseX = x;
        lastMouseY = y;
        
        glutPostRedisplay();
    }
}

// Mouse button
void mouseButton(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            isMouseDown = true;
            lastMouseX = x;
            lastMouseY = y;
        } else {
            isMouseDown = false;
        }
    }
    
    if (button == 3) {
        cameraDistance -= 0.5f;
        if (cameraDistance < 5.0f) cameraDistance = 5.0f;
        glutPostRedisplay();
    } else if (button == 4) {
        cameraDistance += 0.5f;
        if (cameraDistance > 25.0f) cameraDistance = 25.0f;
        glutPostRedisplay();
    }
}

// Main
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutCreateWindow("Buraco Negro 3D - Interestelar Style");
    
    init();
    
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouseButton);
    glutMotionFunc(mouseMotion);
    glutTimerFunc(0, timer, 0);
    
    glutMainLoop();
    return 0;
}