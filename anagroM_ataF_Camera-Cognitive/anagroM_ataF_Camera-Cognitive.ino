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
byte TxByte = 0x0;
#define SERIALMODE 0
#define SMILEY 0
//For sending letters to the arduino
void I2C_TxHandler(void){ //Not important for understanding
  Wire.write(TxByte);
}

//Send picture to pc and letter to arduino
void photo_save() { //Not important for understanding
  fb = esp_camera_fb_get();
  char letter='X';
  int sumWhite=0;
  int sumBlack=0;
  int border=50;
  int percBorder=80;
  int percWhite=0;
  int percBlack=0;
  int allPix=0;
  for(int y=0;y<=96;y++){
    for(int x=0;x<=96;x++){
      if(askPix(x,y)>border){sumWhite++;}
      else{sumBlack++;}
    }
  }
  allPix=sumWhite+sumBlack;
  percWhite=(sumWhite/allPix)*100;
  percBlack=(sumBlack/allPix)*100;
  if(abs(percBlack-percWhite)>percBorder){
    letter = 'X';
  }
  else{
    letter = checkCognitive();
  }
  //colourCheck();
  TxByte = letter;
  #if SERIALMODE == 0
    Serial.write(START_CODE, 4);
    Serial.write(fb->buf, fb->len);
  #else
    colourCheck();
    Serial.println(letter);
  #endif
  esp_camera_fb_return(fb);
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

//Display letter on pc screen
void showLetter(int xtl, int ytl, char input){
  if(input=='H'){
    writePix(xtl+0,ytl+0,0);
    writePix(xtl+1,ytl+0,255);
    writePix(xtl+2,ytl+0,255);
    writePix(xtl+3,ytl+0,255);
    writePix(xtl+4,ytl+0,0);
    writePix(xtl+0,ytl+1,0);
    writePix(xtl+1,ytl+1,255);
    writePix(xtl+2,ytl+1,255);
    writePix(xtl+3,ytl+1,255);
    writePix(xtl+4,ytl+1,0);
    writePix(xtl+0,ytl+2,0);
    writePix(xtl+1,ytl+2,0);
    writePix(xtl+2,ytl+2,0);
    writePix(xtl+3,ytl+2,0);
    writePix(xtl+4,ytl+2,0);
    writePix(xtl+0,ytl+3,0);
    writePix(xtl+1,ytl+3,255);
    writePix(xtl+2,ytl+3,255);
    writePix(xtl+3,ytl+3,255);
    writePix(xtl+4,ytl+3,0);
    writePix(xtl+0,ytl+4,0);
    writePix(xtl+1,ytl+4,255);
    writePix(xtl+2,ytl+4,255);
    writePix(xtl+3,ytl+4,255);
    writePix(xtl+4,ytl+4,0);
  }
  else if(input=='S'){
    writePix(xtl+0,ytl+0,0);
    writePix(xtl+1,ytl+0,0);
    writePix(xtl+2,ytl+0,0);
    writePix(xtl+3,ytl+0,0);
    writePix(xtl+4,ytl+0,0);
    writePix(xtl+0,ytl+1,0);
    writePix(xtl+1,ytl+1,255);
    writePix(xtl+2,ytl+1,255);
    writePix(xtl+3,ytl+1,255);
    writePix(xtl+4,ytl+1,255);
    writePix(xtl+0,ytl+2,0);
    writePix(xtl+1,ytl+2,0);
    writePix(xtl+2,ytl+2,0);
    writePix(xtl+3,ytl+2,0);
    writePix(xtl+4,ytl+2,0);
    writePix(xtl+0,ytl+3,255);
    writePix(xtl+1,ytl+3,255);
    writePix(xtl+2,ytl+3,255);
    writePix(xtl+3,ytl+3,255);
    writePix(xtl+4,ytl+3,0);
    writePix(xtl+0,ytl+4,0);
    writePix(xtl+1,ytl+4,0);
    writePix(xtl+2,ytl+4,0);
    writePix(xtl+3,ytl+4,0);
    writePix(xtl+4,ytl+4,0);
  }
  else if(input=='U'){
    writePix(xtl+0,ytl+0,0);
    writePix(xtl+1,ytl+0,255);
    writePix(xtl+2,ytl+0,255);
    writePix(xtl+3,ytl+0,255);
    writePix(xtl+4,ytl+0,0);
    writePix(xtl+0,ytl+1,0);
    writePix(xtl+1,ytl+1,255);
    writePix(xtl+2,ytl+1,255);
    writePix(xtl+3,ytl+1,255);
    writePix(xtl+4,ytl+1,0);
    writePix(xtl+0,ytl+2,0);
    writePix(xtl+1,ytl+2,255);
    writePix(xtl+2,ytl+2,255);
    writePix(xtl+3,ytl+2,255);
    writePix(xtl+4,ytl+2,0);
    writePix(xtl+0,ytl+3,0);
    writePix(xtl+1,ytl+3,255);
    writePix(xtl+2,ytl+3,255);
    writePix(xtl+3,ytl+3,255);
    writePix(xtl+4,ytl+3,0);
    writePix(xtl+0,ytl+4,0);
    writePix(xtl+1,ytl+4,0);
    writePix(xtl+2,ytl+4,0);
    writePix(xtl+3,ytl+4,0);
    writePix(xtl+4,ytl+4,0);
  }
  else if(input=='R'){
    writePix(xtl+0,ytl+0,0);
    writePix(xtl+1,ytl+0,0);
    writePix(xtl+2,ytl+0,0);
    writePix(xtl+3,ytl+0,0);
    writePix(xtl+4,ytl+0,0);
    writePix(xtl+0,ytl+1,0);
    writePix(xtl+1,ytl+1,255);
    writePix(xtl+2,ytl+1,255);
    writePix(xtl+3,ytl+1,255);
    writePix(xtl+4,ytl+1,0);
    writePix(xtl+0,ytl+2,0);
    writePix(xtl+1,ytl+2,0);
    writePix(xtl+2,ytl+2,0);
    writePix(xtl+3,ytl+2,0);
    writePix(xtl+4,ytl+2,0);
    writePix(xtl+0,ytl+3,0);
    writePix(xtl+1,ytl+3,0);
    writePix(xtl+2,ytl+3,255);
    writePix(xtl+3,ytl+3,255);
    writePix(xtl+4,ytl+3,255);
    writePix(xtl+0,ytl+4,0);
    writePix(xtl+1,ytl+4,255);
    writePix(xtl+2,ytl+4,0);
    writePix(xtl+3,ytl+4,0);
    writePix(xtl+4,ytl+4,255);
  }
  else if(input=='Y'){
    writePix(xtl+0,ytl+0,0);
    writePix(xtl+1,ytl+0,255);
    writePix(xtl+2,ytl+0,255);
    writePix(xtl+3,ytl+0,255);
    writePix(xtl+4,ytl+0,0);
    writePix(xtl+0,ytl+1,0);
    writePix(xtl+1,ytl+1,255);
    writePix(xtl+2,ytl+1,255);
    writePix(xtl+3,ytl+1,255);
    writePix(xtl+4,ytl+1,0);
    writePix(xtl+0,ytl+2,255);
    writePix(xtl+1,ytl+2,0);
    writePix(xtl+2,ytl+2,255);
    writePix(xtl+3,ytl+2,0);
    writePix(xtl+4,ytl+2,255);
    writePix(xtl+0,ytl+3,255);
    writePix(xtl+1,ytl+3,255);
    writePix(xtl+2,ytl+3,0);
    writePix(xtl+3,ytl+3,255);
    writePix(xtl+4,ytl+3,255);
    writePix(xtl+0,ytl+4,255);
    writePix(xtl+1,ytl+4,255);
    writePix(xtl+2,ytl+4,0);
    writePix(xtl+3,ytl+4,255);
    writePix(xtl+4,ytl+4,255);
  }
  else if(input=='G'){
    writePix(xtl+0,ytl+0,0);
    writePix(xtl+1,ytl+0,0);
    writePix(xtl+2,ytl+0,0);
    writePix(xtl+3,ytl+0,0);
    writePix(xtl+4,ytl+0,0);
    writePix(xtl+0,ytl+1,0);
    writePix(xtl+1,ytl+1,255);
    writePix(xtl+2,ytl+1,255);
    writePix(xtl+3,ytl+1,255);
    writePix(xtl+4,ytl+1,255);
    writePix(xtl+0,ytl+2,0);
    writePix(xtl+1,ytl+2,255);
    writePix(xtl+2,ytl+2,255);
    writePix(xtl+3,ytl+2,0);
    writePix(xtl+4,ytl+2,0);
    writePix(xtl+0,ytl+3,0);
    writePix(xtl+1,ytl+3,255);
    writePix(xtl+2,ytl+3,255);
    writePix(xtl+3,ytl+3,255);
    writePix(xtl+4,ytl+3,0);
    writePix(xtl+0,ytl+4,0);
    writePix(xtl+1,ytl+4,0);
    writePix(xtl+2,ytl+4,0);
    writePix(xtl+3,ytl+4,0);
    writePix(xtl+4,ytl+4,0);
  }
  else if(input=='B'){
    writePix(xtl+0,ytl+0,0);
    writePix(xtl+1,ytl+0,0);
    writePix(xtl+2,ytl+0,0);
    writePix(xtl+3,ytl+0,0);
    writePix(xtl+4,ytl+0,0);
    writePix(xtl+0,ytl+1,0);
    writePix(xtl+1,ytl+1,255);
    writePix(xtl+2,ytl+1,255);
    writePix(xtl+3,ytl+1,255);
    writePix(xtl+4,ytl+1,0);
    writePix(xtl+0,ytl+2,0);
    writePix(xtl+1,ytl+2,0);
    writePix(xtl+2,ytl+2,0);
    writePix(xtl+3,ytl+2,0);
    writePix(xtl+4,ytl+2,255);
    writePix(xtl+0,ytl+3,0);
    writePix(xtl+1,ytl+3,255);
    writePix(xtl+2,ytl+3,255);
    writePix(xtl+3,ytl+3,255);
    writePix(xtl+4,ytl+3,0);
    writePix(xtl+0,ytl+4,0);
    writePix(xtl+1,ytl+4,0);
    writePix(xtl+2,ytl+4,0);
    writePix(xtl+3,ytl+4,0);
    writePix(xtl+4,ytl+4,0);
  }
  else if(input=='W'){
    writePix(xtl+0,ytl+0,0);
    writePix(xtl+1,ytl+0,255);
    writePix(xtl+2,ytl+0,255);
    writePix(xtl+3,ytl+0,255);
    writePix(xtl+4,ytl+0,0);
    writePix(xtl+0,ytl+1,0);
    writePix(xtl+1,ytl+1,255);
    writePix(xtl+2,ytl+1,0);
    writePix(xtl+3,ytl+1,255);
    writePix(xtl+4,ytl+1,0);
    writePix(xtl+0,ytl+2,0);
    writePix(xtl+1,ytl+2,255);
    writePix(xtl+2,ytl+2,0);
    writePix(xtl+3,ytl+2,255);
    writePix(xtl+4,ytl+2,0);
    writePix(xtl+0,ytl+3,0);
    writePix(xtl+1,ytl+3,255);
    writePix(xtl+2,ytl+3,0);
    writePix(xtl+3,ytl+3,255);
    writePix(xtl+4,ytl+3,0);
    writePix(xtl+0,ytl+4,0);
    writePix(xtl+1,ytl+4,0);
    writePix(xtl+2,ytl+4,255);
    writePix(xtl+3,ytl+4,0);
    writePix(xtl+4,ytl+4,0);
  }
  else{ // X
    writePix(xtl+0,ytl+0,0);
    writePix(xtl+1,ytl+0,255);
    writePix(xtl+2,ytl+0,255);
    writePix(xtl+3,ytl+0,255);
    writePix(xtl+4,ytl+0,0);
    writePix(xtl+0,ytl+1,255);
    writePix(xtl+1,ytl+1,0);
    writePix(xtl+2,ytl+1,255);
    writePix(xtl+3,ytl+1,0);
    writePix(xtl+4,ytl+1,255);
    writePix(xtl+0,ytl+2,255);
    writePix(xtl+1,ytl+2,255);
    writePix(xtl+2,ytl+2,0);
    writePix(xtl+3,ytl+2,255);
    writePix(xtl+4,ytl+2,255);
    writePix(xtl+0,ytl+3,255);
    writePix(xtl+1,ytl+3,0);
    writePix(xtl+2,ytl+3,255);
    writePix(xtl+3,ytl+3,0);
    writePix(xtl+4,ytl+3,255);
    writePix(xtl+0,ytl+4,0);
    writePix(xtl+1,ytl+4,255);
    writePix(xtl+2,ytl+4,255);
    writePix(xtl+3,ytl+4,255);
    writePix(xtl+4,ytl+4,0);
  }
}
//checks inside the size of a given segment if it is mostly white or black
char checkSegment(int blcx, int blcy, int trcx, int trcy){ //x-coordinate-bottom-left etc.
  int height=blcy-trcy;
  int width=trcx-blcx;
  int temp=0;
  int avg=0;
  int tempAvg=0;
  int border=210;
  for(int y=trcy;y<=blcy;y++){
    for(int x=blcx;x<=trcx;x++){
      int pixColor=0;
      if(askPix(x,y)>80){pixColor=255;}
      else{pixColor=0;}
      tempAvg=((tempAvg*temp)+pixColor)/(temp+1);
      temp++;
    }
  }
  avg=tempAvg;
  int highest = trcy;
  int lowest = blcy;
  int rightest = trcx;
  int leftest = blcx;
  for(int x=leftest;x<=rightest;x++){
    writePix(x,highest,200);
    writePix(x,lowest,200);
  }
  for(int y=highest;y<=lowest;y++){
    writePix(rightest,y,200);
    writePix(leftest,y,200);
  }
  if(avg>border){
    return 'W';
    /*for(int y=trcy;y<=blcy;y++){
      for(int x=blcx;x<=trcx;x++){
        int tempCol=askPix(x,y)+50;
        if(tempCol>250){tempCol=250;}
        writePix(x,y,tempCol);
      }
    }*/
  }
  else{
    return 'S';
    /*for(int y=trcy;y<=blcy;y++){
      for(int x=blcx;x<=trcx;x++){
        int tempCol=askPix(x,y)-50;
        if(tempCol<0){tempCol=0;}
        writePix(x,y,tempCol);
      }
    }*/
  }
}
//checks inside the size of a given segment if it is mostly white or black
double checkForWhite(int blcx, int blcy, int trcx, int trcy){ //x-coordinate-bottom-left etc.
  double sumWhite = 0;
  double count = 0;
  for(int x = blcx; x < trcx; x++){
    for(int y = trcy; y < blcy; y++){
      if(askPix(x,y)>140){
        sumWhite++;
        //writePix(x,y,255);
      }
      else{
        //writePix(x,y,0);
      }
      count++;
    }
  }
  double percWhite = (sumWhite/count)*100;
  #if SERIALMODE == 1
  Serial.println("White: " + String(sumWhite));
  Serial.println("Count: " + String(count));
  Serial.println(("Percentage: " + String(percWhite));
  #endif
  return percWhite;
}
//determines the colour of a given segment, white excluded
char checkSegmentColour(int blcx, int blcy, int trcx, int trcy){ //x-coordinate-bottom-left etc.
  long sumU = 0;
  long sumV = 0;
  long sumY = 0;
  int count = 0;
  for(int x = blcx; x < trcx; x++){
    for(int y = trcy; y < blcy; y++){
      sumU += get_U(x,y);
      sumV += get_V(x,y);
      sumY += askPix(x,y);
      count ++;
    }
  }
  int avgU=sumU/count;
  int avgV=sumV/count;
  int avgY=sumY/count;
  /*#if SERIALMODE == 1
  Serial.println("Y: " + String(avgY));
  Serial.println("U: " + String(avgU));
  Serial.println("V: " + String(avgV));
  #endif*/
  int highest = trcy;
  int lowest = blcy;
  int rightest = trcx;
  int leftest = blcx;
  for(int x=leftest;x<=rightest;x++){
    writePix(x,highest,200);
    writePix(x,lowest,200);
  }
  for(int y=highest;y<=lowest;y++){
    writePix(rightest,y,200);
    writePix(leftest,y,200);
  }
  if(avgV>155){ //red
    return 'R';
  }
  else if(avgY<90){ //black
    return 'S';
  }
  else if(avgU>110){ //blue
    return 'B';
  }
  else if(avgV<125){ //green
    return 'G';
  }
  else{ //yellow
    return 'Y';
  }
}
//Colour to Number
int CtoN(char input){
  int output = 0;
  switch(input){
    case 'B':
      output=2;
      break;
    case 'G':
      output=1;
      break;
    case 'Y':
      output=0;
      break;
    case 'R':
      output=-1;
      break;
    case 'S':
      output=-2;
      break;
  }
  return output;
}
//for testing purposes: displays the colour of one entire detection box
void colourCheck(){
  w=fb->width;
  h=fb->height;
  int pixMin1;
  int pixMin2;
  int min1;
  int min2;
  int pixMax1;
  int pixMax2;
  int max1;
  int max2;
  int tol=1;
  int goalMax=22; //20
  int goalMin=-37; //-35
  int min1x, min1y, min2x, min2y, max1x, max1y, max2x, max2y = 0;
  int highest=96;
  int lowest=0;
  int leftest=96;
  int rightest=0;
  for(int y=0;y<h;y+=(w/96)){
    pixMin1=0;
    pixMin2=0;
    min1=255;
    min2=255;
    pixMax1=0;
    pixMax2=0;
    max1=-255;
    max2=-255;
    min1x, min1y, min2x, min2y, max1x, max1y, max2x, max2y = 0;
    for(int x=0;x<w-1;x++){
      if(askPix(x,y)-askPix(x+1,y)<min1){
        pixMin1=x+y*w;
        min1x=x;
        min1y=y;
        min1=askPix(x,y)-askPix(x+1,y);
        if(min1y<highest && min1-tol<goalMin){highest=min1y;}
        else if(min1y>lowest && min1-tol<goalMin){lowest=min1y;}
        if(min1x<leftest && min1-tol<goalMin){leftest=min1x;}
        else if(min1x>rightest && min1-tol<goalMin){rightest=min1x;}
      }
      else if(askPix(x,y)-askPix(x+1,y)<min2){
        pixMin2=x+y*w;
        min2x=x;
        min2y=y;
        min2=askPix(x,y)-askPix(x+1,y);
        if(min2y<highest && min2-tol<goalMin){highest=min1y;}
        else if(min2y>lowest && min2-tol<goalMin){lowest=min1y;}
        if(min2x<leftest && min2-tol<goalMin){leftest=min2x;}
        else if(min2x>rightest && min2-tol<goalMin){rightest=min2x;}
      }
      else if(askPix(x,y)-askPix(x+1,y)>max1){
        pixMax1=x+y*w;
        max1x=x;
        max1y=y;
        max1=askPix(x,y)-askPix(x+1,y);
        if(max1y<highest && max1-tol>goalMax){highest=min1y;}
        else if(max1y>lowest && max1-tol>goalMax){lowest=min1y;}
        if(max1x<leftest && max1-tol>goalMax){leftest=max1x;}
        else if(max1x>rightest && max1-tol>goalMax){rightest=max1x;}
      }
      else if(askPix(x,y)-askPix(x+1,y)>max2){
        pixMax2=x+y*w;
        max2x=x;
        max2y=y;
        max2=askPix(x,y)-askPix(x+1,y);
        if(max2y<highest && max2-tol>goalMax){highest=min1y;}
        else if(max2y>lowest && max2-tol>goalMax){lowest=min1y;}
        if(max2x<leftest && max2-tol>goalMax){leftest=max2x;}
        else if(max2x>rightest && max2-tol>goalMax){rightest=max2x;}
      }
    }
  }
  int width=rightest-leftest;
  int height=lowest-highest;
  int blcx=leftest; //bottom-left-corner-x-coordinate
  int blcy=lowest; //bottom-left-corner-y-coordinate
  int trcx=rightest; //top-right-corner-x-coordinate
  int trcy=highest; //top-right-corner-y-coordinate
  for(int x=leftest;x<=rightest;x++){
    writePix(x,highest,150);
    writePix(x,lowest,150);
  }
  for(int y=highest;y<=lowest;y++){
    writePix(rightest,y,150);
    writePix(leftest,y,150);
  }
  checkForWhite(blcx, blcy, trcx, trcy);
}

//Searches for cognitive victims in the camera image
char checkCognitive(){
  w=fb->width;
  h=fb->height;
  int pixMin1, pixMin2, min1, min2, pixMax1, pixMax2, max1, max2;
  int tol=1;
  int goalMax=22; //20
  int goalMin=-37; //-35
  int min1x, min1y, min2x, min2y, max1x, max1y, max2x, max2y = 0;
  int highest=96;
  int lowest=0;
  int leftest=96;
  int rightest=0;
  for(int y=0;y<h;y+=(w/96)){
    pixMin1=0;
    pixMin2=0;
    min1=255;
    min2=255;
    pixMax1=0;
    pixMax2=0;
    max1=-255;
    max2=-255;
    min1x, min1y, min2x, min2y, max1x, max1y, max2x, max2y = 0;
    for(int x=0;x<w-1;x++){
      if(askPix(x,y)-askPix(x+1,y)<min1){
        pixMin1=x+y*w;
        min1x=x;
        min1y=y;
        min1=askPix(x,y)-askPix(x+1,y);
        if(min1y<highest && min1-tol<goalMin){highest=min1y;}
        else if(min1y>lowest && min1-tol<goalMin){lowest=min1y;}
        if(min1x<leftest && min1-tol<goalMin){leftest=min1x;}
        else if(min1x>rightest && min1-tol<goalMin){rightest=min1x;}
      }
      else if(askPix(x,y)-askPix(x+1,y)<min2){
        pixMin2=x+y*w;
        min2x=x;
        min2y=y;
        min2=askPix(x,y)-askPix(x+1,y);
        if(min2y<highest && min2-tol<goalMin){highest=min1y;}
        else if(min2y>lowest && min2-tol<goalMin){lowest=min1y;}
        if(min2x<leftest && min2-tol<goalMin){leftest=min2x;}
        else if(min2x>rightest && min2-tol<goalMin){rightest=min2x;}
      }
      else if(askPix(x,y)-askPix(x+1,y)>max1){
        pixMax1=x+y*w;
        max1x=x;
        max1y=y;
        max1=askPix(x,y)-askPix(x+1,y);
        if(max1y<highest && max1-tol>goalMax){highest=min1y;}
        else if(max1y>lowest && max1-tol>goalMax){lowest=min1y;}
        if(max1x<leftest && max1-tol>goalMax){leftest=max1x;}
        else if(max1x>rightest && max1-tol>goalMax){rightest=max1x;}
      }
      else if(askPix(x,y)-askPix(x+1,y)>max2){
        pixMax2=x+y*w;
        max2x=x;
        max2y=y;
        max2=askPix(x,y)-askPix(x+1,y);
        if(max2y<highest && max2-tol>goalMax){highest=min1y;}
        else if(max2y>lowest && max2-tol>goalMax){lowest=min1y;}
        if(max2x<leftest && max2-tol>goalMax){leftest=max2x;}
        else if(max2x>rightest && max2-tol>goalMax){rightest=max2x;}
      }
    }
  }
  int width=rightest-leftest;
  int height=lowest-highest;
  int blcx=leftest; //bottom-left-corner-x-coordinate
  int blcy=lowest; //bottom-left-corner-y-coordinate
  int trcx=rightest; //top-right-corner-x-coordinate
  int trcy=highest; //top-right-corner-y-coordinate
  char result = 'X';
  for(int x=leftest;x<=rightest;x++){
    writePix(x,highest,150);
    writePix(x,lowest,150);
  }
  for(int y=highest;y<=lowest;y++){
    writePix(rightest,y,150);
    writePix(leftest,y,150);
  }
  if((width>70 || height>70) || (width<5 || height<5)){
    result = 'X';
  }
  else if(checkForWhite(blcx, blcy, trcx, trcy)>50){
    char seg1 = checkSegment(blcx+(width*0.3), blcy-(height*0.35), trcx-(width*0.3), trcy+(height*0.5));
    char seg2 = checkSegment(blcx+(width*0.3), blcy-(height*0.1), trcx-(width*0.3), trcy+(height*0.75));
    showLetter(0, 0, seg1);
    showLetter(0, 6, seg2);
    if(seg1=='S'){
      if(seg2=='S'){
        result = 'X';
      }
      else{
        result = 'H';
      }
    }
    else{
      if(seg2=='S'){
        result = 'U';
      }
      else{
        result = 'S';
      }
    }
  }
  else{
    char seg1 = checkSegmentColour(blcx+(width*0.35), blcy-(height*0.9), trcx-(width*0.35), trcy);
    char seg2 = checkSegmentColour(blcx+(width*0.35), blcy-(height*0.8), trcx-(width*0.35), trcy+(height*0.1));
    char seg3 = checkSegmentColour(blcx+(width*0.35), blcy-(height*0.7), trcx-(width*0.35), trcy+(height*0.2));
    char seg4 = checkSegmentColour(blcx+(width*0.40), blcy-(height*0.6), trcx-(width*0.40), trcy+(height*0.3));
    char seg5 = checkSegmentColour(blcx+(width*0.40), blcy-(height*0.4), trcx-(width*0.40), trcy+(height*0.4));
    showLetter(0, 0, seg1);
    showLetter(0, 6, seg2);
    showLetter(0, 12, seg3);
    showLetter(0, 18, seg4);
    showLetter(0, 24, seg5);
    int preresult = 0;
    preresult+=(CtoN(seg1)+CtoN(seg2)+CtoN(seg3)+CtoN(seg4)+CtoN(seg5));
    if(preresult==0){
      result = 'U';
    }
    else if(preresult==1){
      result = 'S';
    }
    else if(preresult==2){
      result = 'H';
    }
    else{
      result = 'X';
    }
  }
  showLetter(91, 0, result);
  return result;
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
void loop() {
  // Get the current time
  unsigned long now = millis();

  //take a picture every second
  if ((now - lastCaptureTime) >= 20) {
    photo_save();
    lastCaptureTime = now;
  }
}
