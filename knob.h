#include <ESP_Knob.h>

ESP_Knob *knob;
extern bool debug;

void onKnobLeftEventCallback(int count, void *usr_data)
{
    if(debug)Serial.printf("Detect left event, count is %d\n", count);
}

void onKnobRightEventCallback(int count, void *usr_data)
{
    if(debug)Serial.printf("Detect right event, count is %d\n", count);
}

void onKnobHighLimitEventCallback(int count, void *usr_data)
{
    if(debug)Serial.printf("Detect high limit event, count is %d\n", count);
}

void onKnobLowLimitEventCallback(int count, void *usr_data)
{
    if(debug)Serial.printf("Detect low limit event, count is %d\n", count);
}

void onKnobZeroEventCallback(int count, void *usr_data)
{
    if(debug)Serial.printf("Detect zero event, count is %d\n", count);
}

void ksetup() {
    //Serial.begin(115200);
    Serial.println("ESP_Knob example");

		knob = new ESP_Knob(CLK_PIN, DT_PIN);
    knob->invertDirection();
    knob->begin();
    knob->attachLeftEventCallback(onKnobLeftEventCallback);
    knob->attachRightEventCallback(onKnobRightEventCallback);
    knob->attachHighLimitEventCallback(onKnobHighLimitEventCallback);
    knob->attachLowLimitEventCallback(onKnobLowLimitEventCallback);
    knob->attachZeroEventCallback(onKnobZeroEventCallback);
}

