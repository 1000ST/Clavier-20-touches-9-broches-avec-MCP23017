#include <Wire.h>
#include <Adafruit_MCP23X17.h>
#include <LiquidCrystal_I2C.h>

Adafruit_MCP23X17 mcp1;
#define I2CADDRmcp1       0x23           // Adresse module MCP23017 N°1
#define I2CADDRlcd1       0x27           // Adresse ecran lcd N°1
LiquidCrystal_I2C lcd1(I2CADDRlcd1, 20, 4);

// Configuration clavier 4x5
const byte ROWS_5x4 = 4;
const byte COLS_5x4 = 5;

// Définition des touches (à adapter selon besoins)
char touches_5x4[ROWS_5x4][COLS_5x4] = {
  {'*', 'H', 'B', 'E', 'V'},
  {'#', '3', '6', '9', 'D'},
  {'Y', '2', '5', '8', '0'},
  {'X', '1', '4', '7', 'G'}
};

// ------------------------------------------------------------------------------------
// FONCTION DE GESTION DU CLAVIER 5x4 SUR MCP23017
// ------------------------------------------------------------------------------------
char obtentionToucheClavier()
{
  for (int r = 0; r < ROWS_5x4; r++)
  {
    mcp1.digitalWrite(r, LOW);              // On met la ligne actuelle à LOW

    for (int c = 0; c < COLS_5x4; c++)
    {
      if (mcp1.digitalRead(c + 8) == LOW)   // Si la colonne est à LOW, la touche est pressée
      {
        mcp1.digitalWrite(r, HIGH);         // On remet la ligne à HIGH avant de sortir
        return touches_5x4[r][c];
      }
    }
    mcp1.digitalWrite(r, HIGH);              // On remet la ligne à HIGH
  }
  return '\0';                               // Aucune touche pressée
}     // FIN char obtentionToucheClavier()

// ------------------------------------------------------------------------------------
// FONCTION AFFICHAGE TOUCHE CLAVIER 5x4 SUR MCP23017
// ------------------------------------------------------------------------------------
void affichageToucheClavier()
{
  char touche5x4 = obtentionToucheClavier();
  
  if (touche5x4 != '\0') {
    Serial.print(F("Touche pressee : "));
    Serial.println(touche5x4);
    lcd1.clear();
    lcd1.setCursor(0, 0);
    lcd1.print(F("Touche:"));
    lcd1.setCursor(0, 1);
    lcd1.print(touche5x4);
    delay(200); // Anti-rebond simple
  }
}     // FIN affichageToucheClavier()

// ------------------------------------------------------------------------------------
// SETUP
// ------------------------------------------------------------------------------------
void setup()
{
  Serial.begin(9600);
  while (!Serial);
  lcd1.clear();

  if (!mcp1.begin_I2C(I2CADDRmcp1))
  {
    Serial.println(F("Erreur : MCP23017 non trouvé."));
    lcd1.setCursor(0, 0);
    lcd1.print(F("MCP23017 non trouve."));
    while (1);
  }

  for (int x = 0; x < ROWS_5x4; x++)        // Configuration des broches MCP23017
  {
    mcp1.pinMode(x, OUTPUT);                // Lignes (GPA0-3) en SORTIE
    mcp1.digitalWrite(x, HIGH);
  }

  for (int y = 0; y < COLS_5x4; y++)         // Les broches GPB commencent à index 8 dans bibliothèque Adafruit
  {
    mcp1.pinMode(y + 8, INPUT_PULLUP);       // Colonnes (GPB0-4) en ENTREE avec Pull-up activé
  }
  Serial.println(F("Clavier 20 touches prêt !"));

  // Initialisation lcd1
  lcd1.init();
  lcd1.backlight();
  lcd1.setCursor(0, 0);
  lcd1.print(F("MCP23017 trouve."));
  lcd1.setCursor(0, 1);
  lcd1.print(F("Systeme pret"));
  lcd1.setCursor(0, 2);
  lcd1.print(F("Pressez touche ..."));
}

// ------------------------------------------------------------------------------------
// BOUCLE
// ------------------------------------------------------------------------------------
void loop()
{
  affichageToucheClavier();
}
