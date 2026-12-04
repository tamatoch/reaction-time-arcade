const int ledPin = 8;
const int buttonPin = 2;

unsigned long startTime;
unsigned long reactionTime;

void setup() {
    pinMode(ledPin, OUTPUT);
    pinMode(buttonPin, INPUT_PULLUP);
    Serial.begin(9600);

    digitalWrite(ledPin, LOW);
    delay(3000);

    digitalWrite(ledPin, HIGH);
    startTime = millis();

    while (digitalRead(buttonPin) == HIGH) {
    }

    reactionTime = millis() - startTime;

    digitalWrite(ledPin, LOW);

    Serial.print("Reaction time: ");
    Serial.print(reactionTime);
    Serial.println(" ms");
}

void loop() {

}
