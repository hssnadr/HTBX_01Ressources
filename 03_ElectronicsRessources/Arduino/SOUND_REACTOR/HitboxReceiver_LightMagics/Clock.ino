// //----------------------------------------------------------------------------------------------------------------
// //----------------------------------------------------------------------------------------------------------------
// //-------------                                                                                      -------------
// //                                                      TAP
// //-------------                                                                                      -------------
// //----------------------------------------------------------------------------------------------------------------
// //----------------------------------------------------------------------------------------------------------------

// int tempoMS;
// float tempoBPMUser;
// float  tempoBPMSynch;

// unsigned int delayCancelTap = 5000;            // time before cancelling tap tempo (5s)
// const int nTap = 5;
// long lastTapTime = 0;
// int curTapIndex = 0;
// long tapTracking[nTap] = { -1, -1, -1, -1, -1};

// //--------------------------------------------------------
// //                      TAP TRACKING
// //--------------------------------------------------------

// void pushTapTracking(String sourceTap_) {
//   if (millis() - lastTapTime < delayCancelTap) {
//     if (curTapIndex == nTap - 1 && tapTracking[curTapIndex] != -1) {
//       shiftTapArray();
//     }
//     tapTracking[curTapIndex] = millis();

//     // Select source tap
//     if(sourceTap_ == "user"){
//         setTapTempoUser();
//     }
//     if(sourceTap_ == "synched"){
//         setTapTempoSynch();
//     }
//   }
//   else {
//     resetTapArray();
//     tapTracking[curTapIndex] = millis(); // {millis(), -1, -1, -1, -1}
//   }

//   lastTapTime = millis();
//   curTapIndex++;
//   curTapIndex = constrain(curTapIndex, 0, nTap-1);
// }

// void shiftTapArray() {
//   for (int i = 0; i < nTap - 1; i++) {
//     tapTracking[i] = tapTracking[i + 1];
//   }
// }

// void resetTapArray() {
//   for (int i = 0; i < nTap; i++) {
//     tapTracking[i] = -1;
//   }
//   curTapIndex = 0;
// }

// //--------------------------------------------------------
// //                       TAP TEMPO
// //--------------------------------------------------------

// void setTapTempoUser() {
//   int delay_ = getDelay2Tap();
//   setTempoMS(delay_);

//   float bpm_ = 60000.0f / float(delay_);
//   setTempoBPMUser(bpm_);
// }

// void setTapTempoSynch() {
//   int delay_ = getDelay2Tap();
//   setTempoMS(delay_);

//   float bpm_ = 60000.0f / float(delay_);
//   setTempoBPMSynch(bpm_);
// }

// int getDelay2Tap(){
//   int delay_ = 0;       // delay between 2 taps
  
//   if (curTapIndex > 1) {
//     for (int i = 1; i <= curTapIndex; i++) {
//       delay_ += tapTracking[i] - tapTracking[i - 1];
//     }
//     delay_ /= float(curTapIndex); // take mean value
//   }

//   return delay_ ;
// }

// //----------------------------------------------------------------------------------------------------------------
// //----------------------------------------------------------------------------------------------------------------
// //-------------                                                                                      -------------
// //                                                    TEMPO
// //-------------                                                                                      -------------
// //----------------------------------------------------------------------------------------------------------------
// //----------------------------------------------------------------------------------------------------------------

// //--------------------------------------------------------
// //                     TEMPO MILLISECOND
// //--------------------------------------------------------

// void setTempoMS(int delay_) {
//   tempoMS = delay_ ;
// }

// //--------------------------------------------------------
// //                     TEMPO BPM
// //--------------------------------------------------------

// void setTempoBPMUser(float bpm_){
//   tempoBPMUser = bpm_ ;
// }

// void setTempoBPMSynch(float bpm_){
//   tempoBPMSynch = bpm_ ;
// }