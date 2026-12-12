const int ledPin = 6;
const int buttonPin = 2;
const int trigPin = 9;
const int echoPin = 10;
const int lightPin = A1;

const float startDistance = 5.0;
const float resetDistance = 8.0;

bool readyForRound = true;

enum GameState {
    IDLE,
    WAITING,
    REACTION
};

GameState currentState = IDLE;

unsigned long waitingTime = 0;
unsigned long waitingStart = 0;
unsigned long startTime = 0;
unsigned long reactionTime = 0;

const unsigned long sensorInterval = 250;
const unsigned long distanceInterval = 100;

unsigned long lastSensorUpdate = 0;
unsigned long lastDistanceUpdate = 0;

float distance = -1.0;
int lightRaw = 0;
float lightPercent = 0;

int roundLightRaw = 0;
float roundLightPercent = 0;
int brightness = 0;


void setup() {
    pinMode(ledPin, OUTPUT);
    pinMode(buttonPin, INPUT_PULLUP);
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
    pinMode(lightPin, INPUT);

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

    unsigned long duration =
        pulseIn(echoPin, HIGH, 30000);

    if (duration == 0) {
        return -1.0;
    }

    return duration * 0.0343 / 2;
}


int calculateBrightness(int rawValue) {
    int value = map(rawValue, 50, 450, 30, 255);

    return constrain(value, 30, 255);
}


void sendResult() {
    Serial.print("RESULT,");
    Serial.print(reactionTime);
    Serial.print(",");
    Serial.print(roundLightRaw);
    Serial.print(",");
    Serial.print(roundLightPercent, 2);
    Serial.print(",");
    Serial.println(brightness);
}


void sendSensorData() {
    Serial.print("SENSOR,");
    Serial.print(distance, 2);
    Serial.print(",");
    Serial.print(lightRaw);
    Serial.print(",");
    Serial.println(lightPercent, 2);
}


void updateSensors() {

    if (millis() - lastDistanceUpdate >= distanceInterval) {
        lastDistanceUpdate = millis();
        distance = measureDistance();
    }

    if (millis() - lastSensorUpdate >= sensorInterval) {
        lastSensorUpdate = millis();

        lightRaw = analogRead(lightPin);
        lightPercent = lightRaw / 1023.0 * 100;

        sendSensorData();
    }
}


void startRound() {
    readyForRound = false;

    digitalWrite(ledPin, LOW);

    waitingTime = random(2000, 5001);
    waitingStart = millis();

    currentState = WAITING;

    Serial.println("READY");
}


void startReaction() {

    roundLightRaw = analogRead(lightPin);
    roundLightPercent = roundLightRaw / 1023.0 * 100;

    brightness = calculateBrightness(roundLightRaw);

    analogWrite(ledPin, brightness);
    startTime = millis();

    currentState = REACTION;

    Serial.println("GO");
}


void finishRound() {
    reactionTime = millis() - startTime;

    digitalWrite(ledPin, LOW);

    currentState = IDLE;

    sendResult();
}


void updateGame() {

    if (currentState == IDLE) {

        if (distance >= resetDistance) {
            readyForRound = true;
        }

        if (distance > 0 &&
            distance <= startDistance &&
            readyForRound) {

            startRound();
        }
    }

    else if (currentState == WAITING) {

        // Detect early button presses
        if (digitalRead(buttonPin) == LOW) {
            digitalWrite(ledPin, LOW);

            currentState = IDLE;

            Serial.println("FALSE_START");
        }

        // Check whether waiting time has elapsed
        else if (millis() - waitingStart >= waitingTime) {
            startReaction();
        }
    }

    else if (currentState == REACTION) {

        if (digitalRead(buttonPin) == LOW) {
            finishRound();
        }
    }
}


void loop() {
    updateGame();
    updateSensors();
    updateGame();
}
