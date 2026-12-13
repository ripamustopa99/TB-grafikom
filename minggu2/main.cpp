// Minggu 2: jendela, dinding menu, kamera, sofa dan peralatan kasir
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <GL/glut.h>

#define PI 3.14159265f

enum { SOFA, MEJA_KECIL, MEJA_BUNDAR, KURSI };

struct Objek { int jenis; float x, z, sudut; };

// [Nesya] Posisi awal sofa, meja dan kursi
const int JUMLAH = 12;
const Objek benda[JUMLAH] = {
    {SOFA,        -2.85f,  2.70f,  90},
    {MEJA_KECIL,  -1.40f,  3.35f,  90},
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

// [Dadang] Arah kamera dan zoom
float yaw = 45.0f, pitch = 35.264f, zoom = 1.0f;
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

// [Bersama] Tabung tertutup untuk kaki meja, gelas dan pot
void silinder(float x, float y, float z, float r, float t){
    glPushMatrix();
        glTranslatef(x, y, z);
        glRotatef(-90, 1, 0, 0);
        gluCylinder(quad, r, r, t, 32, 1);
        glTranslatef(0, 0, t);
        gluDisk(quad, 0, r, 32, 1);
    glPopMatrix();
}

// [Bersama] Bola untuk daun tanaman
void bola(float x, float y, float z, float r){
    glPushMatrix();
        glTranslatef(x, y, z);
        glutSolidSphere(r, 20, 20);
    glPopMatrix();
}

// [Ripa] Tulisan rata tengah pada dinding dan papan kasir
void teks(float x, float y, float z, float tinggi, const char* s){
    float skala = tinggi / 119.0f, lebar = 0;
    for (const char* c = s; *c; c++) lebar += glutStrokeWidth(GLUT_STROKE_ROMAN, *c);
    glDisable(GL_LIGHTING);
    glLineWidth(tinggi < 0.25f ? 1.6f : 2.5f);
    warna(245, 238, 230);
    glPushMatrix();
        glTranslatef(x - lebar * skala / 2, y, z);
        glScalef(skala, skala, skala);
        for (const char* c = s; *c; c++) glutStrokeCharacter(GLUT_STROKE_ROMAN, *c);
    glPopMatrix();
    glEnable(GL_LIGHTING);
}

// [Ripa] Gelas kopi di meja dan mesin kopi
void gelas(float x, float y, float z){
    warna(245, 245, 245);
    silinder(x, y, z, 0.09f, 0.14f);
    warna(70, 40, 25);
    silinder(x, y + 0.141f, z, 0.07f, 0.005f);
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

// [Nesya] Meja bundar kayu beserta dua gelas
void mejaBundar(){
    warna(38, 36, 40);
    silinder(0, 0, 0, 0.32f, 0.05f);
    silinder(0, 0.05f, 0, 0.06f, 0.82f);
    warna(226, 178, 132);
    silinder(0, 0.87f, 0, 0.52f, 0.07f);
    gelas(-0.18f, 0.94f, 0.05f);
    gelas(0.18f, 0.94f, -0.08f);
}

// [Nesya] Meja kecil di depan sofa
void mejaKecil(float s){
    glPushMatrix();
        glScalef(s, 1, s);
        warna(150, 104, 74);
        for (int i = -1; i <= 1; i += 2)
            kotak(i * 0.65f, 0, 0, 0.12f, 0.28f, 0.6f);
        warna(190, 140, 104);
        kotak(0, 0.28f, 0, 1.7f, 0.1f, 0.75f);
    glPopMatrix();
    gelas(0.35f * s, 0.38f, 0);
}

// [Nesya] Sofa hitam, panjangnya mengikuti skala
void sofa(float s){
    float p = 2.5f * s;
    warna(30, 28, 32);
    for (int i = -1; i <= 1; i += 2)
        for (int j = -1; j <= 1; j += 2)
            kotak(i * (p / 2 - 0.12f), 0, j * 0.38f, 0.08f, 0.14f, 0.08f);
    warna(48, 45, 52);
    kotak(0, 0.14f, 0, p, 0.28f, 0.95f);
    kotak(0, 0.42f, -0.35f, p, 0.68f, 0.25f);
    for (int i = -1; i <= 1; i += 2){
        kotak(i * (p / 2 - 0.13f), 0.42f, 0.08f, 0.26f, 0.38f, 0.79f);
        warna(62, 58, 66);
        kotak(i * (p - 0.54f) / 4, 0.42f, 0.12f, (p - 0.58f) / 2, 0.16f, 0.68f);
        warna(48, 45, 52);
    }
}

// [Nesya] Pot tanaman bulat di dekat jendela
void tanaman(float x, float z){
    warna(36, 34, 38);
    silinder(x, 0, z, 0.22f, 0.45f);
    warna(120, 80, 55);
    silinder(x, 0.45f, z, 0.035f, 0.75f);
    warna(176, 124, 88);
    bola(x, 1.4f, z, 0.29f);
}

// [Ripa] Meja kasir bentuk L, mesin kopi dan mesin kasir
void kasir(){
    warna(176, 122, 88);
    kotak(0.875f, 0, -2.0f, 5.15f, 1.08f, 0.75f);
    kotak(2.9f, 0, -3.6875f, 1.1f, 1.08f, 2.625f);
    warna(232, 188, 146);
    kotak(0.875f, 0, -1.615f, 5.15f, 1.08f, 0.02f);
    warna(245, 214, 180);
    kotak(0.875f, 1.08f, -2.0f, 5.2f, 0.09f, 0.85f);
    kotak(2.9f, 1.08f, -3.7125f, 1.15f, 0.09f, 2.575f);

    warna(34, 32, 36);
    kotak(0.1f, 0.3f, -1.59f, 2.0f, 0.55f, 0.04f);
    teks(0.1f, 0.43f, -1.56f, 0.3f, "Coffee");

    warna(58, 56, 62);
    kotak(-0.95f, 1.17f, -2.02f, 1.25f, 0.85f, 0.7f);
    warna(28, 26, 30);
    kotak(-0.95f, 1.3f, -1.66f, 0.95f, 0.45f, 0.03f);
    for (int i = 0; i < 3; i++) gelas(-1.3f + i * 0.35f, 2.02f, -2.02f);

    warna(70, 68, 74);
    kotak(0.35f, 1.17f, -1.85f, 0.5f, 0.08f, 0.4f);
    warna(34, 32, 36);
    kotak(0.62f, 1.17f, -2.15f, 0.45f, 0.5f, 0.08f);
}

// [Dadang] Papan menu melengkung di dinding gelap
void papan(float x, float y, float r, float t, float z){
    glNormal3f(0, 0, 1);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 100; i++){
        float a = i * 2 * PI / 99;
        float geser = (i < 50) ? t : -t;
        glVertex3f(x + r * cos(a), y + r * sin(a) * 0.6f + geser, z);
    }
    glEnd();
}

// [Dadang] Dinding gelap dengan tulisan Coffee dan papan menu
void dindingMenu(){
    warna(206, 206, 210);
    kotak(-0.1f, 0, -5.12f, 7.1f, 4.2f, 0.2f);
    glDisable(GL_LIGHTING);
    warna(52, 48, 56);
    kotak(0, 0, -5.01f, 6.9f, 4.05f, 0.02f);
    float px[2] = {-2.3f, 1.8f};
    for (int i = 0; i < 2; i++){
        warna(232, 188, 146);
        papan(px[i], 2.5f, 0.7f, 0.45f, -4.97f);
        warna(30, 28, 32);
        papan(px[i], 2.5f, 0.61f, 0.43f, -4.95f);
    }
    glEnable(GL_LIGHTING);
    teks(-2.3f, 2.72f, -4.93f, 0.38f, "latte");
    teks(-2.3f, 2.2f, -4.93f, 0.2f, "FRAPPE");
    teks(1.8f, 2.35f, -4.93f, 0.14f, "AMERICANO");
    teks(-0.25f, 2.65f, -4.95f, 0.48f, "Coffee");
    warna(245, 238, 230);
    kotak(-0.25f, 2.45f, -4.97f, 1.6f, 0.025f, 0.02f);
}

// [Dadang] Jendela gelap bertirai pada dinding kiri
void jendela(float z){
    warna(196, 196, 202);
    kotak(-3.43f, 0.55f, z, 0.04f, 2.8f, 2.75f);
    warna(28, 36, 58);
    kotak(-3.40f, 0.65f, z, 0.03f, 2.6f, 2.55f);
    warna(236, 222, 206);
    for (int i = 0; i < 12; i++)
        kotak(-3.36f, 1.55f + i * 0.14f, z, 0.04f, 0.09f, 2.55f);
    warna(245, 214, 180);
    kotak(-3.32f, 0.5f, z, 0.25f, 0.1f, 2.85f);
}

// [Dadang] Dinding kiri berisi dua jendela
void dindingJendela(){
    warna(232, 232, 236);
    kotak(-3.56f, 0, 0, 0.2f, 4.2f, 10.0f);
    jendela(2.05f);
    jendela(-2.1f);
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

// [Dadang] Cek apakah dinding menghalangi pandangan kamera
bool menghalangi(float nx, float nz){
    return nx * sin(yaw * PI / 180) + nz * cos(yaw * PI / 180) > 0.05f;
}

// [Bersama] Menyusun seluruh objek kafe
void display(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    glTranslatef(-0.21f, 0, -30.0f);
    glRotatef(pitch, 1, 0, 0);
    glRotatef(-yaw, 0, 1, 0);
    glTranslatef(0, -2.2f, 0);

    GLfloat arah[] = {0.2f, 0.8f, 0.5f, 0.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, arah);

    lantai();
    if (!menghalangi(0, -1)) dindingMenu();
    if (!menghalangi(-1, 0)) dindingJendela();
    kasir();
    tanaman(-3.1f, -0.45f);
    tanaman(-3.1f, -3.9f);

    for (int i = 0; i < JUMLAH; i++){
        Objek o = benda[i];
        glPushMatrix();
            glTranslatef(o.x, 0, o.z);
            glRotatef(o.sudut, 0, 1, 0);
            if (o.jenis == SOFA) sofa(1.0f);
            else if (o.jenis == MEJA_KECIL) mejaKecil(1.0f);
            else if (o.jenis == MEJA_BUNDAR) mejaBundar();
            else kursi();
        glPopMatrix();
    }
    glutSwapBuffers();
}

// [Bersama] Proyeksi ortografik sekaligus zoom
void reshape(int w, int h){
    if (h == 0) h = 1;
    float aspek = (float)w / h;
    float s = 6.3f * zoom;
    float sx = aspek > 1 ? s * aspek : s;
    float sy = aspek > 1 ? s : s / aspek;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-sx, sx, -sy, sy, 1.0, 80.0);
    glMatrixMode(GL_MODELVIEW);
}

// [Dadang] Tombol zoom dan keluar
void keyboard(unsigned char key, int x, int y){
    switch (tolower(key))
    {
    case 'z': if (zoom > 0.4f) zoom -= 0.1f; break;
    case 'x': if (zoom < 2.0f) zoom += 0.1f; break;
    case 27: exit(0);
    }
    reshape(glutGet(GLUT_WINDOW_WIDTH), glutGet(GLUT_WINDOW_HEIGHT));
    glutPostRedisplay();
}

// [Dadang] Tombol panah memutar kamera
void specialKeys(int key, int x, int y){
    if (key == GLUT_KEY_LEFT) yaw -= 5;
    if (key == GLUT_KEY_RIGHT) yaw += 5;
    if (key == GLUT_KEY_UP && pitch < 85) pitch += 5;
    if (key == GLUT_KEY_DOWN && pitch > 10) pitch -= 5;
    glutPostRedisplay();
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
    glutCreateWindow("TB-grafikom Minggu 2");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMainLoop();
    return 0;
}
