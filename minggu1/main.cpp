// Minggu 1: ruangan dasar, kursi, meja bundar dan badan kasir
#include <math.h>
#include <GL/glut.h>

enum { SOFA, MEJA_KECIL, MEJA_BUNDAR, KURSI };

struct Objek { int jenis; float x, z, sudut; };

// [Nesya] Posisi awal meja bundar dan kursi
const int JUMLAH = 10;
const Objek benda[JUMLAH] = {
    {MEJA_BUNDAR, -2.20f,  0.18f,   0},
    {MEJA_BUNDAR,  1.29f,  0.05f,   0},
    {MEJA_BUNDAR,  1.04f,  2.67f,   0},
    {KURSI,       -2.90f,  0.55f,  90},
    {KURSI,       -1.40f, -0.15f, -90},
    {KURSI,       -1.20f,  0.90f, 180},
    {KURSI,        0.40f,  0.45f,  90},
    {KURSI,        2.40f,  0.20f, -90},
    {KURSI,        0.15f,  3.00f,  90},
    {KURSI,        2.20f,  2.83f, -90}
};

GLUquadric* quad;

// [Bersama] Mengatur warna objek dengan nilai RGB 0-255
void warna(int r, int g, int b){
    glColor3ub(r, g, b);
}

// [Bersama] Balok dasar, y adalah sisi bawah
void kotak(float x, float y, float z, float p, float t, float l){
    glPushMatrix();
        glTranslatef(x, y + t / 2, z);
        glScalef(p, t, l);
        glutSolidCube(1.0);
    glPopMatrix();
}

// [Bersama] Tabung tertutup untuk kaki meja dan alas
void silinder(float x, float y, float z, float r, float t){
    glPushMatrix();
        glTranslatef(x, y, z);
        glRotatef(-90, 1, 0, 0);
        gluCylinder(quad, r, r, t, 32, 1);
        glTranslatef(0, 0, t);
        gluDisk(quad, 0, r, 32, 1);
    glPopMatrix();
}

// [Dadang] Lantai dipecah kecil supaya cahaya nanti terlihat halus
void lantai(){
    warna(200, 200, 206);
    kotak(0, -0.25f, 0, 7.1f, 0.24f, 10.2f);
    warna(232, 231, 233);
    glNormal3f(0, 1, 0);
    glBegin(GL_QUADS);
    for (float x = -3.45f; x < 3.4f; x += 0.3f)
        for (float z = -5.0f; z < 4.9f; z += 0.25f){
            glVertex3f(x, 0, z);
            glVertex3f(x, 0, z + 0.25f);
            glVertex3f(x + 0.3f, 0, z + 0.25f);
            glVertex3f(x + 0.3f, 0, z);
        }
    glEnd();
}

// [Dadang] Dinding belakang gelap dan dinding kiri
void dinding(){
    warna(206, 206, 210);
    kotak(-0.1f, 0, -5.12f, 7.1f, 4.2f, 0.2f);
    warna(52, 48, 56);
    kotak(0, 0, -5.01f, 6.9f, 4.05f, 0.02f);
    warna(232, 232, 236);
    kotak(-3.56f, 0, 0, 0.2f, 4.2f, 10.0f);
}

// [Nesya] Kursi kayu dengan dudukan dan sandaran hitam
void kursi(){
    warna(176, 132, 96);
    for (int i = -1; i <= 1; i += 2){
        kotak(i * 0.27f, 0, 0.27f, 0.07f, 0.55f, 0.07f);
        kotak(i * 0.27f, 0, -0.27f, 0.07f, 1.2f, 0.07f);
        kotak(i * 0.27f, 0.18f, 0, 0.04f, 0.04f, 0.54f);
    }
    kotak(0, 0.50f, 0, 0.62f, 0.07f, 0.62f);
    warna(38, 36, 40);
    kotak(0, 0.57f, 0.02f, 0.56f, 0.06f, 0.54f);
    kotak(0, 0.90f, -0.27f, 0.50f, 0.25f, 0.06f);
}

// [Nesya] Meja bundar kayu
void mejaBundar(){
    warna(38, 36, 40);
    silinder(0, 0, 0, 0.32f, 0.05f);
    silinder(0, 0.05f, 0, 0.06f, 0.82f);
    warna(226, 178, 132);
    silinder(0, 0.87f, 0, 0.52f, 0.07f);
}

// [Ripa] Badan meja kasir bentuk L beserta alas atasnya
void kasir(){
    warna(176, 122, 88);
    kotak(0.875f, 0, -2.0f, 5.15f, 1.08f, 0.75f);
    kotak(2.9f, 0, -3.6875f, 1.1f, 1.08f, 2.625f);
    warna(232, 188, 146);
    kotak(0.875f, 0, -1.615f, 5.15f, 1.08f, 0.02f);
    warna(245, 214, 180);
    kotak(0.875f, 1.08f, -2.0f, 5.2f, 0.09f, 0.85f);
    kotak(2.9f, 1.08f, -3.7125f, 1.15f, 0.09f, 2.575f);
}

// [Bersama] Menyusun seluruh objek dengan kamera isometrik
void display(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    glTranslatef(-0.21f, 0, -30.0f);
    glRotatef(35.264f, 1, 0, 0);
    glRotatef(-45.0f, 0, 1, 0);
    glTranslatef(0, -2.2f, 0);

    GLfloat arah[] = {0.2f, 0.8f, 0.5f, 0.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, arah);

    lantai();
    dinding();
    kasir();

    for (int i = 0; i < JUMLAH; i++){
        Objek o = benda[i];
        glPushMatrix();
            glTranslatef(o.x, 0, o.z);
            glRotatef(o.sudut, 0, 1, 0);
            if (o.jenis == MEJA_BUNDAR) mejaBundar();
            else kursi();
        glPopMatrix();
    }
    glutSwapBuffers();
}

// [Bersama] Proyeksi ortografik untuk tampilan isometrik
void reshape(int w, int h){
    if (h == 0) h = 1;
    float aspek = (float)w / h;
    float sx = aspek > 1 ? 6.3f * aspek : 6.3f;
    float sy = aspek > 1 ? 6.3f : 6.3f / aspek;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-sx, sx, -sy, sy, 1.0, 80.0);
    glMatrixMode(GL_MODELVIEW);
}

// [Dadang] Cahaya dasar dan latar gelap
void init(){
    quad = gluNewQuadric();
    glClearColor(0.07f, 0.08f, 0.11f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE);
    GLfloat ambien[] = {0.55f, 0.55f, 0.55f, 1};
    GLfloat difus[] = {0.38f, 0.38f, 0.38f, 1};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambien);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, difus);
}

// [Bersama] Membuat jendela program
int main(int argc, char** argv){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(750, 750);
    glutInitWindowPosition(100, 30);
    glutCreateWindow("TB-grafikom Minggu 1");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();
    return 0;
}
