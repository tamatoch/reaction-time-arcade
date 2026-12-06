const int ledPin = 8;
const int buttonPin = 2;
const int trigPin = 9;
const int echoPin = 10;

const float startDistance = 5.0;
const float resetDistance = 8.0;

bool readyForRound = true;

unsigned long startTime;
unsigned long reactionTime;

void setup() {
    pinMode(ledPin, OUTPUT);
    pinMode(buttonPin, INPUT_PULLUP);
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);

    Serial.begin(9600);
    randomSeed(analogRead(A0));

    digitalWrite(ledPin, LOW);
}

float measureDistance() {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);

    digitalWrite(trigPin, LOW);

    unsigned long duration = pulseIn(echoPin, HIGH, 30000);

    if (duration == 0) {
        return -1.0;
    }

    return duration * 0.0343 / 2;
}

void playRound() {
    Serial.println("Get ready!");

    digitalWrite(ledPin, LOW);

    unsigned long waitingTime = random(2000, 5001);
    unsigned long waitingStart = millis();

    while (millis() - waitingStart < waitingTime) {

        if (digitalRead(buttonPin) == LOW) {
            Serial.println("False start!");
            return;
        }
    }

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
    float distance = measureDistance();

    if (distance >= resetDistance) {
        readyForRound = true;
    }

    if (distance > 0 && distance <= startDistance && readyForRound) {
        readyForRound = false;
        playRound();
    }

    delay(100);
}
