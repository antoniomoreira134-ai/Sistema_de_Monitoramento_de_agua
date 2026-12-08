
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// =====================================================
// 1. CONFIGURACAO DO DISPLAY LCD
// =====================================================

LiquidCrystal_I2C lcd(0x27, 16, 2);

// =====================================================
// 2. MAPEAMENTO DOS PINOS
// =====================================================

const int trigPin = 2;
const int echoPin = 3;

const int buzzerPin = 6;

const int ledVerde = 8;
const int ledAmarelo = 9;
const int ledVermelho = 10;

// =====================================================
// 3. CONFIGURACAO DO RESERVATORIO
// =====================================================

const float alturaTotalReservatorio = 8.0;

float distanciaSensorFundo = 14.21;

const float volumeMaximoMl = 550.0;

const unsigned long intervalo = 1000;

const unsigned long tempoLimiteEco = 30000;

unsigned long ultimaMedicao = 0;
unsigned long inicioFase = 0;
unsigned long inicioEco = 0;
unsigned long inicioEsperaEco = 0;

// =====================================================
// 4. ESTADOS DE OPERACAO
// =====================================================

enum Estado {
  INICIALIZANDO,
  ALTO,
  MEDIO,
  BAIXO,
  FALHA_SEM_ECO,
  FALHA_DISTANCIA
};

Estado estadoAtual = INICIALIZANDO;

enum FaseMedicao {
  OCIOSO,
  TRIG_BAIXO,
  TRIG_ALTO,
  ESPERA_SUBIDA,
  ESPERA_DESCIDA
};

FaseMedicao fase = OCIOSO;

// =====================================================
// 5. VARIAVEIS DO FILTRO E CALIBRACAO
// =====================================================

float leituras[3];

int indiceLeitura = 0;

bool filtroInicializado = false;
bool calibrar = false;

// =====================================================
// 6. CONFIGURACAO INICIAL
// =====================================================

void setup() {

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(buzzerPin, OUTPUT);

  pinMode(ledVerde, OUTPUT);
  pinMode(ledAmarelo, OUTPUT);
  pinMode(ledVermelho, OUTPUT);

  digitalWrite(trigPin, LOW);

  Serial.begin(9600);

  // Inicializacao corrigida do LCD
  Wire.begin();
  lcd.init();
  lcd.backlight();

  escreverLCD(0, "Sistema Nivel");
  escreverLCD(1, "Iniciando...");

  Serial.println("Sistema iniciado.");
  Serial.println("Digite C para calibrar");
  Serial.println("com o reservatorio vazio.");

  ultimaMedicao = millis();
}

// =====================================================
// 7. FUNCAO PRINCIPAL
// =====================================================

void loop() {

  if (fase == OCIOSO) {

    verificarComandos();

    unsigned long agora = millis();

    if (agora - ultimaMedicao >= intervalo) {

      ultimaMedicao = agora;

      digitalWrite(trigPin, LOW);

      inicioFase = micros();

      fase = TRIG_BAIXO;
    }
  }

  atualizarSensor();
}

// =====================================================
// 8. MEDICAO ULTRASSONICA
// =====================================================

void atualizarSensor() {

  unsigned long agora = micros();

  switch (fase) {

    case OCIOSO:
      break;

    case TRIG_BAIXO:

      if (agora - inicioFase >= 2) {

        digitalWrite(trigPin, HIGH);

        inicioFase = micros();

        fase = TRIG_ALTO;
      }

      break;

    case TRIG_ALTO:

      if (agora - inicioFase >= 10) {

        digitalWrite(trigPin, LOW);

        inicioEsperaEco = micros();

        fase = ESPERA_SUBIDA;
      }

      break;

    case ESPERA_SUBIDA:

      if (agora - inicioEsperaEco >= tempoLimiteEco) {

        fase = OCIOSO;

        tratarFalha(FALHA_SEM_ECO);

      } else if (digitalRead(echoPin) == HIGH) {

        inicioEco = micros();

        fase = ESPERA_DESCIDA;
      }

      break;

    case ESPERA_DESCIDA:

      if (agora - inicioEco >= tempoLimiteEco) {

        fase = OCIOSO;

        tratarFalha(FALHA_SEM_ECO);

      } else if (digitalRead(echoPin) == LOW) {

        unsigned long duracao = micros() - inicioEco;

        fase = OCIOSO;

        float distancia = duracao * 0.034 / 2.0;

        processarLeitura(distancia);
      }

      break;
  }
}

// =====================================================
// 9. PROCESSAMENTO DA LEITURA
// =====================================================

void processarLeitura(float distancia) {

  if (distancia < 2.0 || distancia > 400.0) {

    tratarFalha(FALHA_DISTANCIA);

    return;
  }

  if (calibrar) {

    calibrar = false;

    if (distancia >= alturaTotalReservatorio) {

      distanciaSensorFundo = distancia;

      filtroInicializado = false;

      Serial.print("Calibracao concluida: ");
      Serial.print(distanciaSensorFundo);
      Serial.println(" cm");

    } else {

      Serial.println("Calibracao recusada.");
      Serial.println("Confira se o tanque esta vazio.");
    }
  }

  if (distancia > distanciaSensorFundo + 1.0) {

    tratarFalha(FALHA_DISTANCIA);

    return;
  }

  float distanciaFiltrada = filtrarLeitura(distancia);
  Serial.print("Distancia medida: ");
  Serial.print(distancia, 2);
  Serial.print(" | Distancia filtrada: ");
  Serial.println(distanciaFiltrada, 2);

  float nivelAgua = distanciaSensorFundo - distanciaFiltrada;

  if (nivelAgua <= 0.4) {
    nivelAgua = 0;
  }

  if (nivelAgua > alturaTotalReservatorio) {
    nivelAgua = alturaTotalReservatorio;
  }

  int porcentagem =
    (nivelAgua / alturaTotalReservatorio) * 100;

  if (porcentagem > 50) {

    definirEstado(ALTO);

  } else if (porcentagem > 20) {

    definirEstado(MEDIO);

  } else {

    definirEstado(BAIXO);
  }

  // Conversao proporcional da altura para volume em mL
  float volumeMl =
    (nivelAgua / alturaTotalReservatorio) * volumeMaximoMl;

  mostrarVolume(volumeMl);

  Serial.print("Volume: ");
  Serial.print(volumeMl, 0);
  Serial.print(" mL | Nivel: ");
  Serial.print(porcentagem);
  Serial.println("%");
}

// =====================================================
// 10. FILTRO DE MEDIANA
// =====================================================

float filtrarLeitura(float valor) {

  if (!filtroInicializado) {

    for (int i = 0; i < 3; i++) {
      leituras[i] = valor;
    }

    indiceLeitura = 0;

    filtroInicializado = true;
  }

  leituras[indiceLeitura] = valor;

  indiceLeitura = (indiceLeitura + 1) % 3;

  float a = leituras[0];
  float b = leituras[1];
  float c = leituras[2];

  if (a > b) {
    float aux = a;
    a = b;
    b = aux;
  }

  if (b > c) {
    float aux = b;
    b = c;
    c = aux;
  }

  if (a > b) {
    float aux = a;
    a = b;
    b = aux;
  }

  return b;
}

// =====================================================
// 11. MAQUINA DE ESTADOS
// =====================================================

void definirEstado(Estado novoEstado) {

  if (estadoAtual == novoEstado) {
    return;
  }

  estadoAtual = novoEstado;

  digitalWrite(ledVerde, LOW);
  digitalWrite(ledAmarelo, LOW);
  digitalWrite(ledVermelho, LOW);

  noTone(buzzerPin);

  switch (estadoAtual) {

    case ALTO:

      escreverLCD(0, "Nivel: ALTO");

      digitalWrite(ledVerde, HIGH);

      break;

    case MEDIO:

      escreverLCD(0, "Nivel: MEDIO");

      digitalWrite(ledAmarelo, HIGH);

      break;

    case BAIXO:

      escreverLCD(0, "Nivel: BAIXO");

      digitalWrite(ledVermelho, HIGH);

      tone(buzzerPin, 1000);

      break;

    case FALHA_SEM_ECO:

      escreverLCD(0, "Erro no sensor");
      escreverLCD(1, "Sem eco");

      digitalWrite(ledVermelho, HIGH);

      tone(buzzerPin, 1000);

      break;

    case FALHA_DISTANCIA:

      escreverLCD(0, "Erro no sensor");
      escreverLCD(1, "Fora da faixa");

      digitalWrite(ledVermelho, HIGH);

      tone(buzzerPin, 1000);

      break;

    case INICIALIZANDO:

      escreverLCD(0, "Sistema Nivel");
      escreverLCD(1, "Iniciando...");

      break;
  }
}

// =====================================================
// 12. TRATAMENTO DE FALHAS
// =====================================================

void tratarFalha(Estado falha) {

  filtroInicializado = false;

  if (calibrar) {

    calibrar = false;

    Serial.println("Falha durante a calibracao.");
  }

  definirEstado(falha);

  if (falha == FALHA_SEM_ECO) {

    Serial.println("ERRO: ausencia de eco");

  } else {

    Serial.println("ERRO: distancia fora da faixa");
  }
}

// =====================================================
// 13. EXIBICAO DO VOLUME NO DISPLAY
// =====================================================

void mostrarVolume(float volume) {

  char mensagem[17];

  int mililitros = (int)(volume + 0.5);

  snprintf(
    mensagem,
    sizeof(mensagem),
    "Volume: %d mL",
    mililitros
  );

  escreverLCD(1, mensagem);
}

// =====================================================
// 14. ESCRITA NO LCD
// =====================================================

void escreverLCD(int linha, const char* texto) {

  lcd.setCursor(0, linha);

  bool terminou = false;

  for (int i = 0; i < 16; i++) {

    if (!terminou && texto[i] == '\0') {
      terminou = true;
    }

    if (terminou) {

      lcd.print(' ');

    } else {

      lcd.print(texto[i]);
    }
  }
}

// =====================================================
// 15. MODO DE CALIBRACAO
// =====================================================

void verificarComandos() {

  if (Serial.available() > 0) {

    char comando = Serial.read();

    if (comando == 'C' || comando == 'c') {

      calibrar = true;

      Serial.println("Calibracao solicitada.");
    }
  }
}

// =====================================================
// FIM DO PROGRAMA
// =====================================================
