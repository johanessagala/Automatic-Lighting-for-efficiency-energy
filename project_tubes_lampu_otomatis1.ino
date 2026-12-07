
const int PIR1 = 2;
const int PIR2 = 3;
const int LDR = A0;
const int LAMPU = 8;

const int AMBANG_GELAP = 400;
const unsigned long TUNDA = 5000UL;
const unsigned long INTERVAL = 3000UL;

#define MAX_SIZE 30
#define TOTAL_RAM 2048

struct DataSensor {
  unsigned long waktu;
  int cahaya;
  bool gerak;
  bool lampu;
};

struct CircularQueue {
  DataSensor data[MAX_SIZE];
  int front;
  int rear;
  int count;
};

CircularQueue riwayat;

unsigned long gerakTerakhir = 0;
unsigned long waktuSimpan = 0;
bool lampuMenyala = false;

// Fungsi untuk menghitung perkiraan sisa RAM
extern int __heap_start, *__brkval;

int freeMemory() {
  int v;
  return (int)&v -
    (__brkval == 0 ? (int)&__heap_start : (int)__brkval);
}

void initQueue(CircularQueue *q);
void enqueue(CircularQueue *q, DataSensor nilai);
void tampilkanRiwayat(CircularQueue *q);
void tampilkanMemori();

void initQueue(CircularQueue *q) {
  q->front = 0;
  q->rear = -1;
  q->count = 0;
}

void enqueue(CircularQueue *q, DataSensor nilai) {
  if (q->count >= MAX_SIZE) {
    q->front = (q->front + 1) % MAX_SIZE;
    q->count--;
  }

  q->rear = (q->rear + 1) % MAX_SIZE;
  q->data[q->rear] = nilai;
  q->count++;
}

void tampilkanRiwayat(CircularQueue *q) {
  Serial.println();
  Serial.println("=== RIWAYAT SENSOR ===");

  for (int i = 0; i < q->count; i++) {
    int index = (q->front + i) % MAX_SIZE;

    Serial.print("Data ke-");
    Serial.println(i + 1);

    Serial.print("Waktu: ");
    Serial.print(q->data[index].waktu / 1000);
    Serial.println(" detik");

    Serial.print("Cahaya: ");
    Serial.println(q->data[index].cahaya);

    Serial.print("Gerakan: ");
    Serial.println(q->data[index].gerak ? "Ada" : "Tidak ada");

    Serial.print("Lampu: ");
    Serial.println(q->data[index].lampu ? "Menyala" : "Mati");

    Serial.println("----------------");
  }
}

void tampilkanMemori() {
  int sisaRAM = freeMemory();
  int ramTerpakai = TOTAL_RAM - sisaRAM;

  Serial.println();
  Serial.println("=== INFORMASI MEMORI RAM ===");

  Serial.print("Total RAM Arduino: ");
  Serial.print(TOTAL_RAM);
  Serial.println(" byte");

  Serial.print("Perkiraan RAM terpakai: ");
  Serial.print(ramTerpakai);
  Serial.println(" byte");

  Serial.print("Perkiraan sisa RAM: ");
  Serial.print(sisaRAM);
  Serial.println(" byte");

  Serial.print("Ukuran Circular Queue: ");
  Serial.print(sizeof(riwayat));
  Serial.println(" byte");

  Serial.println("============================");
}

void setup() {
  pinMode(PIR1, INPUT);
  pinMode(PIR2, INPUT);
  pinMode(LAMPU, OUTPUT);

  Serial.begin(9600);

  initQueue(&riwayat);

  Serial.println("SISTEM LAMPU OTOMATIS SIAP");
}

void loop() {
  int cahaya = analogRead(LDR);

  bool gelap = cahaya < AMBANG_GELAP;
  bool gerak = digitalRead(PIR1) || digitalRead(PIR2);

  if (gelap && gerak) {
    gerakTerakhir = millis();
    lampuMenyala = true;
  }

  if (!gelap ||
      (lampuMenyala && millis() - gerakTerakhir > TUNDA)) {
    lampuMenyala = false;
  }

  digitalWrite(LAMPU, lampuMenyala ? HIGH : LOW);

  if (millis() - waktuSimpan >= INTERVAL) {
    waktuSimpan = millis();

    DataSensor dataBaru;

    dataBaru.waktu = millis();
    dataBaru.cahaya = cahaya;
    dataBaru.gerak = gerak;
    dataBaru.lampu = lampuMenyala;

    enqueue(&riwayat, dataBaru);

    tampilkanRiwayat(&riwayat);
    tampilkanMemori();
  }
}
