/*
 * SPI Master Test - Teensy 4.1
 * 
 * Sends 18-byte frames to SPI slave (your MicroMod)
 * Transmits every 500ms
 * 
 * Connections:
 * Teensy 4.1 (Master)  →  MicroMod (Slave)
 * Pin 11 (MOSI)        →  Pin 26 (MOSI)
 * Pin 12 (MISO)        ←  Pin 1  (MISO)
 * Pin 13 (SCK)         →  Pin 27 (SCK)
 * Pin 10 (CS)          →  Pin 0  (CS)
 * GND                  →  GND
 */

#include <SPI.h>

// Configuration
const size_t FRAME_SIZE = 18;
const uint32_t INTERVAL_MS = 3;
const int CS_PIN = 10;

// Buffers
uint8_t txFrame[FRAME_SIZE];
uint8_t rxFrame[FRAME_SIZE];

// Timing
uint32_t lastTransfer = 0;
uint32_t transferCount = 0;

void setup() {
    Serial.begin(115200);
    while (!Serial && millis() < 3000);  // Wait for Serial or timeout
    
    Serial.println("═══════════════════════════════════════");
    Serial.println(" Teensy 4.1 SPI Master Test");
    Serial.println("═══════════════════════════════════════");
    Serial.println();
    
    // Setup CS pin
    pinMode(CS_PIN, OUTPUT);
    digitalWrite(CS_PIN, HIGH);  // CS idle high
    
    // Initialize SPI
    SPI.begin();
    
    Serial.println("Configuration:");
    Serial.println("  Frame size: 18 bytes");
    Serial.println("  Interval:   500 ms");
    Serial.println("  SPI Speed:  1 MHz");
    Serial.println("  SPI Mode:   MODE0");
    Serial.println();
    Serial.println("Pin Connections:");
    Serial.println("  CS (10)   → MicroMod Pin 0");
    Serial.println("  MOSI (11) → MicroMod Pin 26");
    Serial.println("  MISO (12) ← MicroMod Pin 1");
    Serial.println("  SCK (13)  → MicroMod Pin 27");
    Serial.println();
    
    // Initialize TX frame with test pattern
    for (int i = 0; i < FRAME_SIZE; i++) {
        txFrame[i] = i + 1;  // 1, 2, 3, ... 18
    }
    
    Serial.println("Starting transfers...");
    Serial.println();
}

void loop() {
    uint32_t now = millis();
    
    // Send frame every 500ms
    if (now - lastTransfer >= INTERVAL_MS) {
        lastTransfer = now;
        transferCount++;
        
        // Update TX frame (optional - make it dynamic)
        // txFrame[0] = transferCount & 0xFF;  // Uncomment to add counter
        
        // Perform SPI transfer
        sendFrame();
        
        // Print results
        printResults();
    }
}

void sendFrame() {
    // Clear RX buffer
    memset(rxFrame, 0, FRAME_SIZE);
    
    // Configure SPI: 1 MHz, MSB first, Mode 0
    SPISettings settings(5000000, MSBFIRST, SPI_MODE0);
    
    // Begin transaction
    SPI.beginTransaction(settings);
    digitalWrite(CS_PIN, LOW);  // Assert CS
    
    // Small delay for slave to detect CS (optional, helps with stability)
    delayMicroseconds(10);
    
    // Transfer 18 bytes
    for (int i = 0; i < FRAME_SIZE; i++) {
        rxFrame[i] = SPI.transfer(txFrame[i]);
    }
    
    // End transaction
    digitalWrite(CS_PIN, HIGH);  // Deassert CS
    SPI.endTransaction();
}

void printResults() {
    Serial.println("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
    Serial.print("Transfer #");
    Serial.println(transferCount);
    Serial.println("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
    
    // Print TX data
    Serial.print("SENT:     ");
    for (int i = 0; i < FRAME_SIZE; i++) {
        if (txFrame[i] < 0x10) Serial.print("0");
        Serial.print(txFrame[i], HEX);
        Serial.print(" ");
    }
    Serial.println();
    
    // Print RX data
    Serial.print("RECEIVED: ");
    for (int i = 0; i < FRAME_SIZE; i++) {
        if (rxFrame[i] < 0x10) Serial.print("0");
        Serial.print(rxFrame[i], HEX);
        Serial.print(" ");
    }
    Serial.println();
    
    // Check if we received valid data (not all zeros)
    bool gotData = false;
    for (int i = 0; i < FRAME_SIZE; i++) {
        if (rxFrame[i] != 0) {
            gotData = true;
            break;
        }
    }
    
    if (gotData) {
        Serial.println("Status:   ✓ Data received");
    } else {
        Serial.println("Status:   ⚠ No response (all zeros)");
    }
    
    Serial.println();
}

/*
 * CONFIGURATION OPTIONS
 * ====================
 * 
 * Change SPI speed:
 *   SPISettings settings(2000000, ...)  // 2 MHz
 *   SPISettings settings(4000000, ...)  // 4 MHz
 * 
 * Change SPI mode:
 *   SPI_MODE0 - CPOL=0, CPHA=0 (most common)
 *   SPI_MODE1 - CPOL=0, CPHA=1
 *   SPI_MODE2 - CPOL=1, CPHA=0
 *   SPI_MODE3 - CPOL=1, CPHA=1
 * 
 * Change transfer interval:
 *   const uint32_t INTERVAL_MS = 1000;  // 1 second
 *   const uint32_t INTERVAL_MS = 100;   // 100ms (10 Hz)
 * 
 * Change CS pin (if needed):
 *   const int CS_PIN = 9;  // Use pin 9 instead
 * 
 * DYNAMIC TX DATA
 * ===============
 * 
 * To make TX data change each transfer, add in sendFrame():
 * 
 *   txFrame[0] = transferCount & 0xFF;      // Add counter
 *   txFrame[1] = (transferCount >> 8) & 0xFF;
 *   txFrame[2] = random(256);                // Random data
 * 
 * TROUBLESHOOTING
 * ===============
 * 
 * No data received (all zeros):
 *   - Check wiring and ground connection
 *   - Verify MicroMod slave is running
 *   - Try adding more delay after CS assertion
 *   - Reduce SPI speed to 500 kHz
 * 
 * Corrupted data:
 *   - Reduce SPI speed
 *   - Check for loose connections
 *   - Add series resistors (22-33Ω) on SPI lines
 *   - Shorten wire connections
 */