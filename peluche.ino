#include <Adafruit_GFX.h>
#include <MCUFRIEND_kbv.h>
#include <TouchScreen.h>

MCUFRIEND_kbv tft;

// Pines del touch (ajusta si es necesario)
#define YP A1
#define XM A2
#define YM 7
#define XP 6

#define TS_MINX 120
#define TS_MAXX 900
#define TS_MINY 70
#define TS_MAXY 920

#define MINPRESSURE 200
#define MAXPRESSURE 1000

TouchScreen ts = TouchScreen(XP, YP, XM, YM, 300);

// Emociones y opciones de comunicación (añadidos SI y NO)
enum Emotion {
  HAPPY,
  SAD,
  SURPRISED,
  ANGRY,
  TENGO_HAMBRE,
  QUIERO_PIS,
  QUIERO_JUGAR,
  TENGO_SUENO,
  NECESITO_AYUDA,
  TENGO_FRIO,
  ESTOY_ASUSTADO,
  SI,
  NO
};
const int totalEmotions = 13;
Emotion actual = HAPPY;
bool firstScreen = true;

// ─── Dibuja un pentágono relleno ───────────────────────────────────────────────
void drawPentagon(int cx, int cy, int R, float rot, uint16_t color) {
  int16_t vx[5], vy[5];
  for (int i = 0; i < 5; i++) {
    float theta = rot + 2 * PI * i / 5.0;
    vx[i] = cx + R * sin(theta);
    vy[i] = cy - R * cos(theta);
  }
  for (int i = 1; i < 4; i++) {
    tft.fillTriangle(vx[0], vy[0], vx[i], vy[i], vx[i+1], vy[i+1], color);
  }
}

// ─── Balón de fútbol ──────────────────────────────────────────────
void drawSoccerBall(int x0, int y0, int R) {
  tft.fillCircle(x0, y0, R, 0xFFFF);
  tft.drawCircle(x0, y0, R, 0x0000);
  uint16_t black = 0x0000;
  int patchR = R / 3;
  drawPentagon(x0, y0, patchR, 0, black);
  for (int k = 0; k < 5; k++) {
    float a = 2 * PI * k / 5.0;
    int px = x0 + 2 * patchR * sin(a);
    int py = y0 - 2 * patchR * cos(a);
    drawPentagon(px, py, patchR, a + PI/5.0, black);
  }
}

// ─── Ícono de "SÍ": círculo verde con ✔ ────────────────────────────────────────
void drawCheck(int x, int y, int r) {
  tft.fillCircle(x, y, r, 0x07E0); // verde
  // dibuja la palomita en blanco
  tft.drawLine(x - r/2, y,   x - r/6, y + r/3, 0xFFFF);
  tft.drawLine(x - r/6, y + r/3, x + r/2, y - r/3, 0xFFFF);
}

// ─── Ícono de "NO": círculo rojo con ✖ ────────────────────────────────────────
void drawCross(int x, int y, int r) {
  tft.fillCircle(x, y, r, 0xF800); // rojo
  // dibuja la cruz en blanco
  tft.drawLine(x - r/2, y - r/2, x + r/2, y + r/2, 0xFFFF);
  tft.drawLine(x + r/2, y - r/2, x - r/2, y + r/2, 0xFFFF);
}

// ─── Dibujo de bocas básicas ──────────────────────────────────────────────────
void drawMouthHappy(int x, int y, int r, uint16_t color) {
  tft.drawLine(x - r/2, y, x - r/4, y + r/3, color);
  tft.drawLine(x - r/4, y + r/3, x + r/4, y + r/3, color);
  tft.drawLine(x + r/4, y + r/3, x + r/2, y, color);
}
void drawMouthSad(int x, int y, int r, uint16_t color) {
  tft.drawLine(x - r/2, y + r/3, x - r/4, y, color);
  tft.drawLine(x - r/4, y, x + r/4, y, color);
  tft.drawLine(x + r/4, y, x + r/2, y + r/3, color);
}
void drawMouthAngry(int x, int y, int r, uint16_t color) {
  tft.drawLine(x - r/2, y + r/3, x + r/2, y + r/3, color);
}

// ─── Dibuja la cara, balón o ícono según emoción/opción ───────────────────────
void drawEmotion(int x, int y, int r, Emotion e) {
  // ── Opciones SI y NO ──────────────────────────────────────────────────────
  if (e == SI) {
    drawCheck(x, y, r);
    tft.setTextSize(2);
    tft.setTextColor(0xFFFF);
    const char* txt = "Sí";
    int16_t tbx, tby; uint16_t tbw, tbh;
    tft.getTextBounds(txt, 0,0, &tbx,&tby,&tbw,&tbh);
    tft.setCursor(x - tbw/2, y + r + 8);
    tft.print(txt);
    return;
  }
  if (e == NO) {
    drawCross(x, y, r);
    tft.setTextSize(2);
    tft.setTextColor(0xFFFF);
    const char* txt = "No";
    int16_t tbx, tby; uint16_t tbw, tbh;
    tft.getTextBounds(txt, 0,0, &tbx,&tby,&tbw,&tbh);
    tft.setCursor(x - tbw/2, y + r + 8);
    tft.print(txt);
    return;
  }

  // ── Opción QUIERO_JUGAR ────────────────────────────────────────────────────
  if (e == QUIERO_JUGAR) {
    drawSoccerBall(x, y, r);
    const char* phrase = "¡Quiero jugar!";
    tft.setTextSize(2);
    tft.setTextColor(0xFFFF);
    int16_t tbx, tby; uint16_t tbw, tbh;
    tft.getTextBounds(phrase, 0,0,&tbx,&tby,&tbw,&tbh);
    tft.setCursor(x - tbw/2, y + r + 10);
    tft.print(phrase);
    return;
  }

  // ── Resto de emociones: cara y boca ────────────────────────────────────────
  uint16_t faceColor, mouthColor;
  switch(e) {
    case HAPPY:         faceColor=0xFFE0; mouthColor=0xF800; break;
    case SAD:           faceColor=0x001F; mouthColor=0x07FF; break;
    case SURPRISED:     faceColor=0xFD20; mouthColor=0x0000; break;
    case ANGRY:         faceColor=0xF800; mouthColor=0x0000; break;
    case TENGO_HAMBRE:  faceColor=0xFFE0; mouthColor=0x0000; break;
    case QUIERO_PIS:    faceColor=0x07E0; mouthColor=0x0000; break;
    case TENGO_SUENO:   faceColor=0x8410; mouthColor=0x0000; break;
    case NECESITO_AYUDA:faceColor=0xFFE0; mouthColor=0xF800; break;
    case TENGO_FRIO:    faceColor=0x07FF; mouthColor=0x0000; break;
    case ESTOY_ASUSTADO:faceColor=0xFFE0; mouthColor=0x001F; break;
    default:            faceColor=0x0000; mouthColor=0xFFFF; break;
  }
  tft.fillCircle(x, y, r, faceColor);
  tft.drawCircle(x, y, r, 0x0000);

  // Ojos
  int eyeR = r/6;
  int eyeY = y - r/3;
  int eyeXoff = r/2 - 8;
  switch(e) {
    case TENGO_SUENO:
      tft.drawLine(x - eyeXoff - eyeR, eyeY, x - eyeXoff + eyeR, eyeY, 0x0000);
      tft.drawLine(x + eyeXoff - eyeR, eyeY, x + eyeXoff + eyeR, eyeY, 0x0000);
      break;
    case NECESITO_AYUDA:
      tft.fillCircle(x - eyeXoff, eyeY, eyeR+3, 0x0000);
      tft.fillCircle(x + eyeXoff, eyeY, eyeR+3, 0x0000);
      tft.fillCircle(x - eyeXoff, eyeY, eyeR, 0xFFFF);
      tft.fillCircle(x + eyeXoff, eyeY, eyeR, 0xFFFF);
      break;
    case ESTOY_ASUSTADO:
      tft.fillCircle(x - eyeXoff, eyeY, eyeR+4, 0xFFFF);
      tft.fillCircle(x + eyeXoff, eyeY, eyeR+4, 0xFFFF);
      tft.fillCircle(x - eyeXoff, eyeY, eyeR-1, 0x0000);
      tft.fillCircle(x + eyeXoff, eyeY, eyeR-1, 0x0000);
      break;
    default:
      tft.fillCircle(x - eyeXoff, eyeY, eyeR, 0x0000);
      tft.fillCircle(x + eyeXoff, eyeY, eyeR, 0x0000);
      tft.fillCircle(x - eyeXoff-3, eyeY-2, 3, 0xFFFF);
      tft.fillCircle(x + eyeXoff-3, eyeY-2, 3, 0xFFFF);
      break;
  }

  // Boca y detalles
  switch(e) {
    case HAPPY:
      drawMouthHappy(x, y+r/4, r/2, mouthColor);
      break;
    case SAD:
      drawMouthSad(x, y+r/4, r/2, mouthColor);
      break;
    case SURPRISED:
      tft.fillCircle(x, y+r/4, r/6, mouthColor);
      break;
    case ANGRY:
      drawMouthAngry(x, y+r/4, r/2, mouthColor);
      tft.drawLine(x-r/2, y-r/2, x-r/6, y-r/3, mouthColor);
      tft.drawLine(x+r/6, y-r/3, x+r/2, y-r/2, mouthColor);
      break;
    case TENGO_HAMBRE:
      tft.fillTriangle(x-r/6, y+r/6, x+r/6, y+r/6, x, y+r/2, mouthColor);
      // nube y manzana...
      {
        int nx=x+r, ny=y-r;
        tft.fillCircle(nx, ny, r/3, 0xFFFF);
        tft.fillCircle(nx+r/4, ny+r/8, r/4,0xFFFF);
        tft.fillCircle(nx+r/3, ny-r/6, r/5,0xFFFF);
        tft.fillCircle(nx+r/2, ny+r/8, r/4,0xFFFF);
        tft.fillCircle(nx+r/5, ny+r/3, r/4,0xFFFF);
        int mx=nx+r/4, my=ny, mr=r/6;
        tft.fillCircle(mx,my,mr,0xF800);
        tft.drawLine(mx,my-mr,mx,my-mr-5,0x07E0);
        tft.fillTriangle(mx,my-mr-5,mx+4,my-mr-2,mx+2,my-mr-8,0x07E0);
      }
      break;
    case QUIERO_PIS:
    case TENGO_SUENO:
      tft.drawLine(x-r/6, y+r/4, x+r/6, y+r/4, mouthColor);
      if (e==TENGO_SUENO) {
        // nube de sueño
        int nx=x+r, ny=y-r;
        tft.fillCircle(nx, ny, r/3, 0xFFFF);
        tft.fillCircle(nx+r/4, ny+r/8, r/4,0xFFFF);
        tft.fillCircle(nx+r/3, ny-r/6, r/5,0xFFFF);
        tft.fillCircle(nx+r/2, ny+r/8, r/4,0xFFFF);
        tft.fillCircle(nx+r/5, ny+r/3, r/4,0xFFFF);
        tft.setTextColor(0x001F);
        tft.setTextSize(2);
        tft.setCursor(nx-r/4,ny-r/6);
        tft.print("zzz");
      }
      break;
    case NECESITO_AYUDA:
      tft.fillRect(x-r/6,y+r/6,r/3,r/4,mouthColor);
      break;
    case TENGO_FRIO:
      for(int i=-r/3;i<r/3;i+=4){
        int yo=(i%8==0)?y+r/4+2:y+r/4-2;
        tft.drawPixel(x+i,yo,mouthColor);
        tft.drawPixel(x+i+1,yo,mouthColor);
      }
      break;
    case ESTOY_ASUSTADO:
      tft.fillRect(x-r/12,y+r/4,r/6,r/8,mouthColor);
      break;
  }

  // Texto de la emoción
  const char* phrase;
  switch(e) {
    case HAPPY:         phrase="¡Estoy feliz!";break;
    case SAD:           phrase="¡Estoy triste!";break;
    case SURPRISED:     phrase="¡Estoy sorprendido!";break;
    case ANGRY:         phrase="¡Estoy enojado!";break;
    case TENGO_HAMBRE:  phrase="¡Tengo hambre!";break;
    case QUIERO_PIS:    phrase="¡Quiero hacer pis!";break;
    case TENGO_SUENO:   phrase="¡Quiero dormir!";break;
    case NECESITO_AYUDA:phrase="¡Necesito ayuda!";break;
    case TENGO_FRIO:    phrase="¡Tengo frio!";break;
    case ESTOY_ASUSTADO:phrase="¡Estoy asustado!";break;
    default:            phrase="";break;
  }
  if (e < SI) {
    tft.setTextSize(2);
    tft.setTextColor(0xFFFF);
    int16_t tbx,tby; uint16_t tbw,tbh;
    tft.getTextBounds(phrase,0,0,&tbx,&tby,&tbw,&tbh);
    tft.setCursor(x - tbw/2, y + r + 10);
    tft.print(phrase);
  }
}

void setup() {
  Serial.begin(9600);
  uint16_t ID = tft.readID();
  if(ID==0xD3D3||ID==0x0000) ID=0x9341;
  tft.begin(ID);
  tft.setRotation(1);

  // Pantalla de bienvenida
  tft.fillScreen(0xFFE0);
  tft.setTextSize(3);
  tft.setTextColor(0x780F);
  const char* welcome="¡Hola, soy Ian!";
  int16_t bx,by; uint16_t bw,bh;
  tft.getTextBounds(welcome,0,0,&bx,&by,&bw,&bh);
  tft.setCursor((320-bw)/2,(240-bh)/2);
  tft.print(welcome);
}

void loop() {
  TSPoint p = ts.getPoint();
  pinMode(XM,OUTPUT);
  pinMode(YP,OUTPUT);
  if(p.z>MINPRESSURE&&p.z<MAXPRESSURE){
    int x = map(p.y,TS_MINY,TS_MAXY,0,320);
    int y = map(p.x,TS_MINX,TS_MAXX,0,240);
    if(firstScreen){
      firstScreen=false;
      actual=HAPPY;
      tft.fillScreen(0x0000);
      drawEmotion(160,120,80,actual);
    } else {
      if(x<160)
        actual = Emotion((actual-1+totalEmotions)%totalEmotions);
      else
        actual = Emotion((actual+1)%totalEmotions);
      tft.fillScreen(0x0000);
      drawEmotion(160,120,80,actual);
    }
    delay(300);
  }
}