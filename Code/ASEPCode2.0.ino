#include <WiFi.h>
#include <WebServer.h>

// ================= WIFI =================

const char* ssid = "iQOO Z7 5G";
const char* password = "shams777";

// ================= SERVER =================

WebServer server(80);

// ================= PINS =================

const int neckSensor = 34;
const int backSensor = 35;
const int fsrSensor  = 32;

const int ledPin = 25;
const int buzzerPin = 26;

// ================= VARIABLES =================

int neckValue = 0;
int backValue = 0;
int fsrValue = 0;

int postureScore = 0;

unsigned long badPostureStart = 0;
bool timerRunning = false;

// ==========================================

String getStatus(int score)
{
  if(score >= 90) return "EXCELLENT";
  if(score >= 75) return "GOOD";
  if(score >= 50) return "WARNING";
  if(score >= 25) return "POOR";
  return "CRITICAL";
}

// ==========================================

String getColor(int score)
{
  if(score >= 75) return "#00ff88";
  if(score >= 50) return "#ffd700";
  return "#ff4d4d";
}

// ==========================================

String getHTML()
{
  neckValue = analogRead(neckSensor);
  backValue = analogRead(backSensor);
  fsrValue = analogRead(fsrSensor);

  postureScore = 0;

  // ===== SCORE CALCULATION =====

  // Neck (40 Marks)
  if(neckValue >= 80)
    postureScore += 40;
  else if(neckValue >= 70)
    postureScore += 30;
  else if(neckValue >= 50)
    postureScore += 15;

  // Back (35 Marks)
  if(backValue >= 2250)
    postureScore += 35;
  else if(backValue >= 2000)
    postureScore += 20;

  // FSR (25 Marks)
  if(fsrValue >= 3000)
    postureScore += 25;
  else if(fsrValue >= 2000)
    postureScore += 10;

  // ===== ISSUE DETECTION =====

  String issue = "Perfect Posture";

  if(neckValue < 70)
    issue = "Neck Bent";

  if(backValue < 2250)
    issue += " | Back Slouching";

  if(fsrValue < 3000 && fsrValue > 100)
    issue += " | Improper Sitting";

  // ===== ALERT SYSTEM =====

  bool badPosture =
      (neckValue < 70) ||
      (backValue < 2250) ||
      (fsrValue < 3000 && fsrValue > 100);

  if(fsrValue < 100)
  {
    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);
    timerRunning = false;
  }
  else
  {
    if(badPosture)
    {
      if(!timerRunning)
      {
        badPostureStart = millis();
        timerRunning = true;
      }

      if(millis() - badPostureStart >= 5000)
      {
        digitalWrite(ledPin, HIGH);
        digitalWrite(buzzerPin, HIGH);
      }
    }
    else
    {
      digitalWrite(ledPin, LOW);
      digitalWrite(buzzerPin, LOW);
      timerRunning = false;
    }
  }

  String status = getStatus(postureScore);
  String color = getColor(postureScore);

  // ===== WEBSITE =====

  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta http-equiv='refresh' content='2'>
<title>Smart Posture Monitor</title>

<style>

body{
background:#0f172a;
font-family:Segoe UI;
color:white;
text-align:center;
padding:20px;
}

.card{
background:#1e293b;
padding:25px;
border-radius:20px;
max-width:700px;
margin:auto;
box-shadow:0px 0px 20px rgba(0,255,255,0.2);
}

.score{
font-size:90px;
font-weight:bold;
}

.status{
font-size:35px;
font-weight:bold;
}

.sensorBox{
display:flex;
justify-content:space-around;
margin-top:20px;
flex-wrap:wrap;
}

.sensor{
background:#334155;
padding:15px;
border-radius:12px;
margin:10px;
width:150px;
}

.issue{
font-size:24px;
margin-top:20px;
color:#ffcc00;
}

</style>
</head>

<body>

<h1>SMART POSTURE MONITOR</h1>

<div class='card'>

<div class='score' style='color:)rawliteral";

  page += color;

  page += R"rawliteral('>)rawliteral";

  page += postureScore;

  page += R"rawliteral(</div>

<div class='status' style='color:)rawliteral";

  page += color;

  page += R"rawliteral('>)rawliteral";

  page += status;

  page += R"rawliteral(</div>

<div class='issue'>Detected Issue: )rawliteral";

  page += issue;

  page += R"rawliteral(</div>

<div class='sensorBox'>

<div class='sensor'>
<h3>Neck</h3>
<p>)rawliteral";

  page += neckValue;

  page += R"rawliteral(</p>
</div>

<div class='sensor'>
<h3>Back</h3>
<p>)rawliteral";

  page += backValue;

  page += R"rawliteral(</p>
</div>

<div class='sensor'>
<h3>FSR</h3>
<p>)rawliteral";

  page += fsrValue;

  page += R"rawliteral(</p>
</div>

</div>

</div>

</body>
</html>
)rawliteral";

  return page;
}

// ==========================================

void handleRoot()
{
  server.send(200, "text/html", getHTML());
}

// ==========================================

void setup()
{
  Serial.begin(115200);

  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(ledPin, LOW);
  digitalWrite(buzzerPin, LOW);

  WiFi.mode(WIFI_STA);
delay(1000);

WiFi.begin(ssid, password);

Serial.print("Connecting");

while(WiFi.status() != WL_CONNECTED)
{
  delay(500);
  Serial.print(".");
}
  Serial.println("\nWiFi Connected");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();
}

// ==========================================

void loop()
{
  server.handleClient();
}