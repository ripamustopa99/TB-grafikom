// Minggu 4: versi final dengan dinding kaca, skala, batas gerak dan info terminal
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <GL/glut.h>
#include <GL/freeglut_ext.h>

#ifndef GL_MULTISAMPLE
#define GL_MULTISAMPLE 0x809D
#endif
#ifndef GL_SAMPLES
#define GL_SAMPLES 0x80A9
#endif

#define PI 3.14159265f

enum { SOFA, MEJA_KECIL, MEJA_BUNDAR, KURSI };

struct Objek { int jenis; float x, z, sudut, skala; };

// [Nesya] Posisi awal sofa, meja dan kursi
const int JUMLAH = 12;
const Objek awal[JUMLAH] = {
    {SOFA,        -2.85f,  2.70f,  90, 1},
    {MEJA_KECIL,  -1.40f,  3.35f,  90, 1},
    {MEJA_BUNDAR, -2.20f,  0.18f,   0, 1},
    {MEJA_BUNDAR,  1.29f,  0.05f,   0, 1},
    {MEJA_BUNDAR,  1.04f,  2.67f,   0, 1},
    {KURSI,       -2.90f,  0.55f,  90, 1},
    {KURSI,       -1.40f, -0.15f, -90, 1},
    {KURSI,       -1.20f,  0.90f, 180, 1},
    {KURSI,        0.40f,  0.45f,  90, 1},
    {KURSI,        2.40f,  0.20f, -90, 1},
    {KURSI,        0.15f,  3.00f,  90, 1},
    {KURSI,        2.20f,  2.83f, -90, 1}
};
Objek benda[JUMLAH];

int pilih = 0;
// [Dadang] Status lampu, arah kamera dan zoom
bool lampuNyala = true;
float yaw = 45.0f, pitch = 35.264f, zoom = 1.0f;
GLUquadric* quad;

// [Bersama] Mengatur warna semua objek dengan nilai RGB 0-255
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

// [Bersama] Tabung tertutup untuk kaki meja, piring, gelas, botol
void silinder(float x, float y, float z, float r, float t){
    glPushMatrix();
        glTranslatef(x, y, z);
        glRotatef(-90, 1, 0, 0);
        gluCylinder(quad, r, r, t, 32, 1);
        glTranslatef(0, 0, t);
        gluDisk(quad, 0, r, 32, 1);
    glPopMatrix();
}

// [Bersama] Bola untuk tanaman, roti dan bohlam lampu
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

// [Ripa] Piring berisi donat
void piring(float x, float y, float z){
    warna(250, 250, 250);
    silinder(x, y, z, 0.2f, 0.03f);
    warna(196, 132, 80);
    glPushMatrix();
        glTranslatef(x, y + 0.07f, z);
        glRotatef(90, 1, 0, 0);
        glutSolidTorus(0.04, 0.09, 12, 24);
    glPopMatrix();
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

// [Nesya] Meja kecil di depan sofa, bisa diskalakan
void mejaKecil(float s){
    glPushMatrix();
        glScalef(s, 1, s);
        warna(150, 104, 74);
        for (int i = -1; i <= 1; i += 2)
            kotak(i * 0.65f, 0, 0, 0.12f, 0.28f, 0.6f);
        warna(190, 140, 104);
        kotak(0, 0.28f, 0, 1.7f, 0.1f, 0.75f);
    glPopMatrix();
    piring(-0.35f * s, 0.38f, 0);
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

// [Ripa] Meja kasir bentuk L lengkap dengan mesin kopi, mesin kasir, etalase dan botol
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

    warna(60, 56, 62);
    kotak(1.75f, 1.17f, -2.0f, 1.3f, 0.07f, 0.7f);
    kotak(1.75f, 1.62f, -2.15f, 1.3f, 0.05f, 0.4f);
    warna(204, 140, 88);
    for (int i = 0; i < 5; i++){
        bola(1.3f + i * 0.23f, 1.33f, -1.85f, 0.1f);
        bola(1.3f + i * 0.23f, 1.33f, -2.15f, 0.1f);
    }
    piring(2.9f, 1.17f, -2.0f);

    for (int i = 0; i < 6; i++){
        float x = 2.65f + (i % 2) * 0.35f, z = -3.4f + (i / 2) * 0.35f;
        warna(150, 82, 55);
        silinder(x, 1.17f, z, 0.1f, 0.38f);
        warna(36, 30, 32);
        silinder(x, 1.55f, z, 0.05f, 0.14f);
    }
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
    // Tanpa lighting supaya warna dinding rata dan tidak belang
    glDisable(GL_LIGHTING);
    if (lampuNyala) warna(52, 48, 56); else warna(30, 28, 34);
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

// [Dadang] Lantai dipecah kecil supaya cahaya lampu terlihat halus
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

// [Dadang] Lampu gantung kerucut hitam
void lampu(float x, float y, float z){
    warna(226, 170, 120);
    silinder(x, y + 0.7f, z, 0.025f, 4.3f - y - 0.7f);
    warna(40, 38, 44);
    glPushMatrix();
        glTranslatef(x, y, z);
        glRotatef(-90, 1, 0, 0);
        glutSolidCone(0.65, 0.75, 40, 8);
    glPopMatrix();
    if (lampuNyala) glDisable(GL_LIGHTING);
    if (lampuNyala) warna(255, 226, 150); else warna(110, 105, 95);
    bola(x, y - 0.02f, z, 0.17f);
    glEnable(GL_LIGHTING);
}

// [Dadang] Sisi dinding yang menghadap mata dibuat tembus pandang
bool menghalangi(float nx, float nz){
    return nx * sin(yaw * PI / 180) + nz * cos(yaw * PI / 180) > 0.05f;
}

// [Dadang] Kaca bening dan rangka pada satu sisi ruangan
void kaca(float x, float z, float p, float l, bool depan){
    warna(150, 154, 164);
    // Sisi depan cukup rel bawah, supaya tidak ada bayangan kaca di dinding belakang
    if (depan){
        kotak(x, 0, z, p, 0.06f, l);
        return;
    }
    for (int i = 0; i <= 3; i++){
        float t = i / 3.0f - 0.5f;
        kotak(x + t * (p > l ? p : 0), 0, z + t * (l > p ? l : 0), 0.08f, 4.0f, 0.08f);
    }
    kotak(x, 4.0f, z, p, 0.08f, l);
    glDepthMask(GL_FALSE);
    glColor4f(0.55f, 0.75f, 0.95f, 0.3f);
    kotak(x, 0, z, p, 4.0f, l);
    glDepthMask(GL_TRUE);
}

// [Nesya] Panah kuning penanda objek terpilih
void penanda(){
    Objek o = benda[pilih];
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    warna(255, 210, 40);
    glPushMatrix();
        glTranslatef(o.x, 2.0f, o.z);
        glRotatef(90, 1, 0, 0);
        glutSolidCone(0.18, 0.4, 24, 2);
    glPopMatrix();
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}

// [Dadang] Cahaya utama dan dua lampu gantung
void aturCahaya(){
    GLfloat arah[] = {0.2f, 0.8f, 0.5f, 0.0f};
    float a = lampuNyala ? 0.55f : 0.25f;
    float d = lampuNyala ? 0.38f : 0.18f;
    GLfloat ambien[] = {a, a, a, 1};
    GLfloat difus[] = {d, d, d, 1};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambien);
    glLightfv(GL_LIGHT0, GL_POSITION, arah);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, difus);

    GLfloat pos1[] = {-2.0f, 2.3f, 2.7f, 1};
    GLfloat pos2[] = {-1.5f, 2.6f, 0.0f, 1};
    GLfloat hangat[] = {0.75f, 0.55f, 0.25f, 1};
    GLenum id[2] = {GL_LIGHT1, GL_LIGHT2};
    for (int i = 0; i < 2; i++){
        glLightfv(id[i], GL_POSITION, i == 0 ? pos1 : pos2);
        glLightfv(id[i], GL_DIFFUSE, hangat);
        glLightf(id[i], GL_QUADRATIC_ATTENUATION, 0.18f);
        if (lampuNyala) glEnable(id[i]); else glDisable(id[i]);
    }
}

// [Bersama] Menyusun seluruh ruangan kafe
void display(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    glTranslatef(-0.21f, 0, -30.0f);
    glRotatef(pitch, 1, 0, 0);
    glRotatef(-yaw, 0, 1, 0);
    glTranslatef(0, -2.2f, 0);
    aturCahaya();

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
            if (o.jenis == SOFA) sofa(o.skala);
            else if (o.jenis == MEJA_KECIL) mejaKecil(o.skala);
            else if (o.jenis == MEJA_BUNDAR) mejaBundar();
            else kursi();
        glPopMatrix();
    }

    lampu(-2.0f, 2.4f, 2.7f);
    lampu(-1.5f, 2.75f, 0.0f);
    penanda();

    // [Ripa] Kaca etalase, digambar terakhir supaya roti tetap terlihat
    glDepthMask(GL_FALSE);
    glColor4f(0.7f, 0.85f, 1.0f, 0.22f);
    kotak(1.75f, 1.24f, -2.0f, 1.3f, 0.45f, 0.7f);
    glDepthMask(GL_TRUE);
    // [Dadang] Dinding kaca di empat sisi
    kaca(0, 5.05f, 7.0f, 0.05f, menghalangi(0, 1));
    kaca(3.5f, 0, 0.05f, 10.0f, menghalangi(1, 0));
    if (menghalangi(0, -1)) kaca(0, -5.05f, 7.0f, 0.05f, true);
    if (menghalangi(-1, 0)) kaca(-3.5f, 0, 0.05f, 10.0f, true);

    glutSwapBuffers();
}

// [Bersama] Proyeksi ortografik supaya tampilan isometrik, sekaligus zoom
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

// [Nesya] Geser objek terpilih, ditolak kalau keluar ruangan atau menabrak kasir
void geser(float dx, float dz){
    float x = benda[pilih].x + dx, z = benda[pilih].z + dz;
    bool diKasir = x > -2.1f && z < -1.2f;
    if (x >= -3.0f && x <= 3.0f && z >= -4.6f && z <= 4.6f && !diKasir){
        benda[pilih].x = x;
        benda[pilih].z = z;
    }
}

// [Nesya] Skala hanya untuk sofa dan meja kecil
void skalakan(float d){
    Objek& o = benda[pilih];
    if (o.jenis != SOFA && o.jenis != MEJA_KECIL) return;
    float maks = o.jenis == SOFA ? 1.6f : 1.4f;
    o.skala += d;
    if (o.skala < 0.7f) o.skala = 0.7f;
    if (o.skala > maks) o.skala = maks;
}

// [Nesya] Kembalikan furnitur, lampu dan kamera ke posisi awal
void reset(){
    for (int i = 0; i < JUMLAH; i++) benda[i] = awal[i];
    pilih = 0;
    lampuNyala = true;
    yaw = 45.0f;
    pitch = 35.264f;
    zoom = 1.0f;
}

// [Nesya] Nama objek yang sedang dipilih, ditulis ke terminal
void infoPilihan(){
    const char* nama[] = {"Sofa", "Meja kecil", "Meja bundar", "Kursi"};
    printf("Objek dipilih: %s (%d/%d)\n", nama[benda[pilih].jenis], pilih + 1, JUMLAH);
    fflush(stdout);
}

// [Nesya] Daftar tombol di terminal
void tampilkanKontrol(){
    puts("========== KONTROL KAFE 3D ==========");
    puts("N          : pilih objek berikutnya (panah kuning)");
    puts("W A S D    : geser objek");
    puts("Q E        : putar objek");
    puts("+ -        : ukuran meja kecil / panjang sofa");
    puts("Panah      : putar kamera");
    puts("Z X        : zoom");
    puts("L          : lampu nyala/mati");
    puts("R          : reset");
    puts("Esc        : keluar");
    puts("=====================================");
}

// [Bersama] Kontrol furnitur, lampu, zoom dan reset
void keyboard(unsigned char key, int x, int y){
    switch (tolower(key))
    {
    case 'n': pilih = (pilih + 1) % JUMLAH; infoPilihan(); break;
    case 'w': geser(0, -0.15f); break;
    case 's': geser(0, 0.15f); break;
    case 'a': geser(-0.15f, 0); break;
    case 'd': geser(0.15f, 0); break;
    case 'q': benda[pilih].sudut += 10; break;
    case 'e': benda[pilih].sudut -= 10; break;
    case '+':
    case '=': skalakan(0.1f); break;
    case '-': skalakan(-0.1f); break;
    case 'l': lampuNyala = !lampuNyala; break;
    case 'z': if (zoom > 0.4f) zoom -= 0.1f; break;
    case 'x': if (zoom < 2.0f) zoom += 0.1f; break;
    case 'r': reset(); infoPilihan(); break;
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

// [Bersama] Pencahayaan, transparansi kaca dan penghalusan garis
void init(){
    quad = gluNewQuadric();
    glClearColor(0.07f, 0.08f, 0.11f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    // [Ripa] Anti-aliasing supaya garis miring halus
    glEnable(GL_MULTISAMPLE);
    glEnable(GL_LINE_SMOOTH);
    GLint sampel = 0;
    glGetIntegerv(GL_SAMPLES, &sampel);
    printf("Anti-aliasing: %d sampel\n", sampel);
    reset();
}

// [Bersama] Membuat jendela dan mendaftarkan callback GLUT
int main(int argc, char** argv){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH | GLUT_MULTISAMPLE);
    glutSetOption(GLUT_MULTISAMPLE, 8);
    glutInitWindowSize(750, 750);
    glutInitWindowPosition(100, 30);
    glutCreateWindow("TB-grafikom Minggu 4");
    init();
    tampilkanKontrol();
    infoPilihan();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMainLoop();
    return 0;
}
