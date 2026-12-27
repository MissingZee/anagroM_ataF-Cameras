#include "esp_camera.h"
#include <Arduino.h>
#include <Wire.h>
#define CAMERA_MODEL_XIAO_ESP32S3 // Has PSRAM
#define START_CODE "\xDE\xAD\xBE\xAF"
#include "camera_pins.h"
unsigned long lastCaptureTime = 0; // Last shooting time
bool camera_sign = false;          // Check camera status
bool sd_sign = false;              // Check sd status
camera_fb_t *fb;
int w;
int h;
char letter='X';
byte TxByte = 0x0;
bool segments[9];

//For sending letters to the arduino
void I2C_TxHandler(void){ //Not important for understanding
  Wire.write(TxByte);
}

//Send picture to pc and letter to arduino
void photo_save() { //Not important for understanding
  fb = esp_camera_fb_get();
  int sumWhite=0;

  Serial.println(floorColour());
  letter = floorColour();
  //showLetter(floorColour());
  TxByte = letter;

  //Serial.write(START_CODE, 4);
  //Serial.write(fb->buf, fb->len);
  esp_camera_fb_return(fb);
}
//Display letter on pc screen
void showLetter(char letter){
  if(letter=='H'){
    writePix(0,0,255);
    writePix(1,0,0);
    writePix(2,0,0);
    writePix(3,0,0);
    writePix(4,0,255);
    writePix(0,1,255);
    writePix(1,1,0);
    writePix(2,1,0);
    writePix(3,1,0);
    writePix(4,1,255);
    writePix(0,2,255);
    writePix(1,2,255);
    writePix(2,2,255);
    writePix(3,2,255);
    writePix(4,2,255);
    writePix(0,3,255);
    writePix(1,3,0);
    writePix(2,3,0);
    writePix(3,3,0);
    writePix(4,3,255);
    writePix(0,4,255);
    writePix(1,4,0);
    writePix(2,4,0);
    writePix(3,4,0);
    writePix(4,4,255);
  }
  else if(letter=='S'){
    writePix(0,0,255);
    writePix(1,0,255);
    writePix(2,0,255);
    writePix(3,0,255);
    writePix(4,0,255);
    writePix(0,1,255);
    writePix(1,1,0);
    writePix(2,1,0);
    writePix(3,1,0);
    writePix(4,1,0);
    writePix(0,2,255);
    writePix(1,2,255);
    writePix(2,2,255);
    writePix(3,2,255);
    writePix(4,2,255);
    writePix(0,3,0);
    writePix(1,3,0);
    writePix(2,3,0);
    writePix(3,3,0);
    writePix(4,3,255);
    writePix(0,4,255);
    writePix(1,4,255);
    writePix(2,4,255);
    writePix(3,4,255);
    writePix(4,4,255);
  }
  else if(letter=='U'){
    writePix(0,0,255);
    writePix(1,0,0);
    writePix(2,0,0);
    writePix(3,0,0);
    writePix(4,0,255);
    writePix(0,1,255);
    writePix(1,1,0);
    writePix(2,1,0);
    writePix(3,1,0);
    writePix(4,1,255);
    writePix(0,2,0);
    writePix(1,2,0);
    writePix(2,2,0);
    writePix(3,2,0);
    writePix(4,2,0);
    writePix(0,3,255);
    writePix(1,3,0);
    writePix(2,3,0);
    writePix(3,3,0);
    writePix(4,3,255);
    writePix(0,4,255);
    writePix(1,4,255);
    writePix(2,4,255);
    writePix(3,4,255);
    writePix(4,4,255);
  }
  else if(letter=='R'){
    writePix(0,0,255);
    writePix(1,0,255);
    writePix(2,0,255);
    writePix(3,0,255);
    writePix(4,0,255);
    writePix(0,1,255);
    writePix(1,1,0);
    writePix(2,1,0);
    writePix(3,1,0);
    writePix(4,1,255);
    writePix(0,2,255);
    writePix(1,2,255);
    writePix(2,2,255);
    writePix(3,2,255);
    writePix(4,2,255);
    writePix(0,3,255);
    writePix(1,3,255);
    writePix(2,3,0);
    writePix(3,3,0);
    writePix(4,3,0);
    writePix(0,4,255);
    writePix(1,4,0);
    writePix(2,4,255);
    writePix(3,4,255);
    writePix(4,4,0);
  }
  else if(letter=='Y'){
    writePix(0,0,255);
    writePix(1,0,0);
    writePix(2,0,0);
    writePix(3,0,0);
    writePix(4,0,255);
    writePix(0,1,255);
    writePix(1,1,0);
    writePix(2,1,0);
    writePix(3,1,0);
    writePix(4,1,255);
    writePix(0,2,0);
    writePix(1,2,255);
    writePix(2,2,0);
    writePix(3,2,255);
    writePix(4,2,0);
    writePix(0,3,0);
    writePix(1,3,0);
    writePix(2,3,255);
    writePix(3,3,0);
    writePix(4,3,0);
    writePix(0,4,0);
    writePix(1,4,0);
    writePix(2,4,255);
    writePix(3,4,0);
    writePix(4,4,0);
  }
  else if(letter=='G'){
    writePix(0,0,255);
    writePix(1,0,255);
    writePix(2,0,255);
    writePix(3,0,255);
    writePix(4,0,255);
    writePix(0,1,255);
    writePix(1,1,0);
    writePix(2,1,0);
    writePix(3,1,0);
    writePix(4,1,0);
    writePix(0,2,255);
    writePix(1,2,0);
    writePix(2,2,0);
    writePix(3,2,255);
    writePix(4,2,255);
    writePix(0,3,255);
    writePix(1,3,0);
    writePix(2,3,0);
    writePix(3,3,0);
    writePix(4,3,255);
    writePix(0,4,255);
    writePix(1,4,255);
    writePix(2,4,255);
    writePix(3,4,255);
    writePix(4,4,255);
  }
  else{ // X
    writePix(0,0,255);
    writePix(1,0,0);
    writePix(2,0,0);
    writePix(3,0,0);
    writePix(4,0,255);
    writePix(0,1,0);
    writePix(1,1,255);
    writePix(2,1,0);
    writePix(3,1,255);
    writePix(4,1,0);
    writePix(0,2,0);
    writePix(1,2,0);
    writePix(2,2,255);
    writePix(3,2,0);
    writePix(4,2,0);
    writePix(0,3,0);
    writePix(1,3,255);
    writePix(2,3,0);
    writePix(3,3,255);
    writePix(4,3,0);
    writePix(0,4,255);
    writePix(1,4,0);
    writePix(2,4,0);
    writePix(3,4,0);
    writePix(4,4,255);
  }
}
//Request value from pixel in array
inline uint8_t askPix(int x,int y){
  if (x < 0 || y < 0) return 0;
  if (x >= fb->width || y >= fb->height){return 0;}
  int offset = (y * fb->width + x) * 2;
  return fb->buf[offset];
}
inline uint8_t get_U(int x, int y){
    if (x < 0 || y < 0) return 0;
    if (x >= fb->width || y >= fb->height)
        return 0;
    int pair = (x / 2);  // group of 2 pixels
    int offset = (y * fb->width + pair * 2) * 2;
    return fb->buf[offset + 1];
}
inline uint8_t get_V(int x, int y){
    if (x < 0 || y < 0) return 0;
    if (x >= fb->width || y >= fb->height)
        return 0;
    int pair = (x / 2);
    int offset = (y * fb->width + pair * 2) * 2;
    return fb->buf[offset + 3];
}
//Write value in array
void writePix(int x,int y,int Y){
  if (x < 0 || y < 0) return;
  if (x >= fb->width || y >= fb->height){return;}
  // Calculate byte offset: 2 bytes per pixel
  int offset = (y * fb->width + x) * 2;
  fb->buf[offset] = Y;
}

void setup() { //Not important for understanding
  Serial.begin(115200);
  Wire.begin(0x55); // Initialize I2C (Slave Mode: address=0x55 )
  Wire.onRequest(I2C_TxHandler);

  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.frame_size = FRAMESIZE_96X96;
  config.pixel_format = PIXFORMAT_YUV422;
  config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
  config.fb_location = CAMERA_FB_IN_PSRAM;
  config.jpeg_quality = 12;
  config.fb_count = 1;
  


  // camera init
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x", err);
    return;
  }

  //diese settings generieren wiederholbare ergebnisse
  sensor_t * s = esp_camera_sensor_get();
  s->set_whitebal(s, 0); //schaltet auto white balance aus.
  s->set_awb_gain(s, 0); //schaltet auto gain aus
  s->set_contrast(s, 2); //setzt kontrast auf maximum
}
char floorColour(){
  w=fb->width;
  h=fb->height;
  long sumU = 0;
  long sumV = 0;
  long sumY = 0;
  int count = 0;
  for(int x = 0; x < w; x++){
    for(int y = 0; y < h; y++){
      sumU += get_U(x,y);
      sumV += get_V(x,y);
      sumY += askPix(x,y);
      count ++;
    }
  }
  int avgU=sumU/count;
  int avgV=sumV/count;
  int avgY=sumY/count;
  Serial.println("Y: "+ String(avgY));
  Serial.println("U: "+ String(avgU));
  Serial.println("V: "+ String(avgV));
  long sumBlack = 0;
  long sumBlue = 0;
  long sumWhite = 0;
  long sumRed = 0;
  for(int x = 0; x <= w; x++){
    for(int y = 0; y <= h; y++){
      if(askPix(x,y)<50){ //black
        sumBlack++;
      }
      else if(askPix(x,y)>150){ //white
        sumWhite++;
      }
      else if(get_V(x,y)<120){ //blue
        sumBlue++;
      }
      else{ //red
        sumRed++;
      }
    }
  }
  Serial.println("Black: "+ String(sumBlack));
  Serial.println("White: "+ String(sumWhite));
  Serial.println("Blue: "+ String(sumBlue));
  Serial.println("Red: "+ String(sumRed));
  int greatest = 0;
  if(sumBlack>greatest){greatest=sumBlack;}
  if(sumWhite>greatest){greatest=sumWhite;}
  if(sumBlue>greatest){greatest=sumBlue;}
  if(sumRed>greatest){greatest=sumRed;}
  if(greatest==sumBlack){return 'S';}
  else if(greatest==sumWhite){return 'W';}
  else if(greatest==sumBlue){return 'B';}
  else{return 'R';}
}

void loop() {
  // Get the current time
  unsigned long now = millis();
  //take a picture every second
  if ((now - lastCaptureTime) >= 20) {
    photo_save();
    lastCaptureTime = now;
  }
}