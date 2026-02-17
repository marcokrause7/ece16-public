int detectGesture()  {
  if(abs(ax -  340) <= noise && abs(ay -340) <= noise && abs(az - 420) <= noise)
    return 0; // facing up

  else if(abs(ax -  340) <= noise && abs(ay -340) <= noise && abs(az - 275) <= noise)
    return 1; // facing down

  else if(abs(ax - prev_ax) > noise || abs(ay - prev_ay) > noise || abs(az - prev_az) > noise)
    return 2; // shake

  // else if(abs(ax - prev_ax) <= noise && abs(ay - prev_ay) <= noise && abs(az - prev_az) <= noise)
  //  return 3; // tilted
}



void printGesture() {
  if(currentState == -1)
    Serial.println("Loading");

  if(currentState == 0)
    Serial.println("Up");

  if(currentState == 1)
    Serial.println("Down");

  if(currentState == 2)
    Serial.println("Shaking");

  // if(currentState == 3)
    // Serial.println("Tilted");
}