#define GSM_RX 16
#define GSM_TX 17

String consumerID = "CID";
String consumerName = "Deepanjan Kayal";
String mobileNumber = "Mobile No.";

int energyUnits = 120;
int ratePerUnit = 6;
int billAmount = 0;

bool monthEnd = true;

void setup()
{
  Serial.begin(9600);
  Serial2.begin(9600, SERIAL_8N1, GSM_RX, GSM_TX);

  Serial.println("ESP32 Smart Energy Meter Started");

  if (monthEnd)
  {
    generateBill();
    sendBillSMS();
    monthEnd = false;
  }
}

void loop()
{
}

void generateBill()
{
  billAmount = energyUnits * ratePerUnit;

  Serial.println("----- MONTH END BILL -----");
  Serial.print("Consumer ID: ");
  Serial.println(consumerID);
  Serial.print("Name: ");
  Serial.println(consumerName);
  Serial.print("Units: ");
  Serial.println(energyUnits);
  Serial.print("Rate: ");
  Serial.println(ratePerUnit);
  Serial.print("Total Bill: Rs ");
  Serial.println(billAmount);
}

void sendBillSMS()
{
  Serial.println("Sending bill via GSM...");
  Serial2.println("AT+CMGF=1");
  Serial2.print("AT+CMGS=\"");
  Serial2.print(mobileNumber);
  Serial2.println("\"");
  Serial2.println("Electricity Bill");
  Serial2.print("ID: ");
  Serial2.println(consumerID);
  Serial2.print("Units: ");
  Serial2.println(energyUnits);
  Serial2.print("Amount: Rs ");
  Serial2.println(billAmount);
  Serial2.println("Thank you");
  Serial2.write(26);
  delay(2000);

  Serial.println("Bill SMS command sent");
}