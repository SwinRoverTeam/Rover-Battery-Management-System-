#include "Pre_charge.h"
#include "Jikong_Handler.h"
#include <stdint.h>
#include <ArduinoJson.h>

uint8_t S2_RX = 18;
uint8_t S2_TX = 17;

uint8_t NUM_CELLS = 12; 
uint16_t BMS_COMMS_TIMEOUT_ms = 1000;
PreCharge Pre_Charger(19, 20);
JikongMessenger JKmessenger(&Serial2, BMS_COMMS_TIMEOUT_ms, NUM_CELLS);
 


String formatString(){
  const JikongMessenger::Warning_Flags* warnings = JKmessenger.get_warning_flags();
  const JikongMessenger::Status_Flags* status = JKmessenger.get_status_flags(); 
  JsonDocument doc;
  JsonObject bms = doc["BMS Data"].to<JsonObject>();
  bms["power_tube_temp_dC"] = JKmessenger.get_power_tube_temp_dC();
  bms["battery_temp_dC"] = JKmessenger.get_battery_temp_dC(); 
  bms["battery_box_temp_dC"] = JKmessenger.get_battery_box_temp_dC();
  bms["total_voltage_mV"] = JKmessenger.get_total_voltage_mV(); 
  bms["get_battery_temp_dC"] = JKmessenger.get_battery_temp_dC(); 
  bms["battery_box_temp_dC"] = JKmessenger.get_battery_box_temp_dC();
  bms["get_total_voltage_mV"] = JKmessenger.get_total_voltage_mV();
  bms["current_dA()"] = JKmessenger.get_current_dA(); 
  bms["remaining_capacity_pct"] = JKmessenger.get_remaining_capacity_pct(); 
  bms["temp_sensor_count_n"] = JKmessenger.get_temp_sensor_count_n();
  bms["cycle_count"] = JKmessenger.get_cycle_count(); 
  bms["total_cycle_capacity_Ah"] = JKmessenger.get_total_cycle_capacity_Ah(); 
  bms["string_count_n"] = JKmessenger.get_string_count_n();
  bms["pack_overvoltage_mV"] = JKmessenger.get_pack_overvoltage_mV(); 
  bms["pack_undervoltage_mV"] = JKmessenger.get_pack_undervoltage_mV(); 
  bms["cell_overvoltage_mV"] = JKmessenger.get_cell_overvoltage_mV();
  bms["cell_overvoltage_recovery_mV"] = JKmessenger.get_cell_overvoltage_recovery_mV();
  bms["cell_overvoltage_delay_s"] = JKmessenger.get_cell_overvoltage_delay_s(); 
  bms["cell_undervoltage_mV"] = JKmessenger.get_cell_undervoltage_mV(); 
  bms["cell_overvoltage_delay_s"] = JKmessenger.get_cell_overvoltage_delay_s(); 
  bms["monomer_undervoltage_release_mV"] = JKmessenger.get_monomer_undervoltage_release_mV(); 
  bms["cell_undervoltage_delay_s"] = JKmessenger.get_cell_undervoltage_mV();
  bms["cell_pressure_diff_protection_mV"] = JKmessenger.get_cell_pressure_diff_protection_mV();
  bms["discharge_overcurrent_A"] = JKmessenger.get_discharge_overcurrent_A();  
  bms["discharge_overcurrent_delay_s"] = JKmessenger.get_discharge_overcurrent_delay_s();
  bms["charge_overcurrent_A"] = JKmessenger.get_charge_overcurrent_A(); 
  bms["charge_overcurrent_delay_s"] = JKmessenger.get_charge_overcurrent_delay_s();
  bms["balance_start_voltage_mV"] = JKmessenger.get_balance_start_voltage_mV(); 
  bms["balance_diff_mV"] = JKmessenger.get_balance_diff_mV(); 
  bms["power_tube_temp_protection_value_dC"] = JKmessenger.get_power_tube_temp_protection_value_dC(); 
  bms["power_tube_temp_recovery_value_dC"] = JKmessenger.get_power_tube_temp_recovery_value_dC(); 
  bms["box_high_temp_dC"] = JKmessenger.get_box_high_temp_dC();
  bms["box_temp_recovery_dC"] = JKmessenger.get_box_temp_recovery_dC();
  bms["battery_temp_diff_dC"] = JKmessenger.get_battery_temp_diff_dC(); 
  bms["charge_high_temp_dC"] = JKmessenger.get_charge_high_temp_dC(); 
  bms["discharge_high_temp_dC"] = JKmessenger.get_discharge_high_temp_dC(); 
  bms["charge_low_temp_dC"] = JKmessenger.get_charge_low_temp_dC();
  bms["charge_low_temp_recovery_dC"] = JKmessenger.get_charge_low_temp_recovery_dC();
  bms["discharge_low_temp_dC"] = JKmessenger.get_discharge_low_temp_dC(); 
  bms["discharge_low_temp_recovery_dC"] = JKmessenger.get_discharge_low_temp_recovery_dC(); 
  bms["battery_string_setting"] = JKmessenger.get_battery_string_setting();
  bms["battery_capacity_setting"] = JKmessenger.get_battery_capacity_setting(); 
  bms["battery_capacity_Ah"] = JKmessenger.get_battery_capacity_Ah(); 
  bms["active_balance"] = status->balance_switch_state ? "ON" : "OFF";  
  bms["charge_mos"] = status->charging_MOS_status ? "ON" : "OFF"; 
  bms["discharge_mos"] = status->discharge_MOS_status ? "ON" : "OFF"; 
  bms["low_capacity"] = warnings->low_capacity ? "WARNING!" : "no alarm"; 
  bms["MOS_tube_OT"] = warnings->MOS_tube_OT ? "WARNING!" : "no alarm";
  bms["charging_OV"] = warnings->charging_OV ? "WARNING!" : "no alarm";
  bms["discharge_UV"] = warnings->discharge_UV ? "WARNING!" : "no alarm";
  bms["battery_OT"] = warnings->battery_OT ? "WARNING!" : "no alarm";
  bms["charging_OC"] = warnings->charging_OC ? "WARNING!" : "no alarm";
  bms["discharge_OC"] = warnings->discharge_OC ? "WARNING!" : "no alarm";
  bms["Cell_pressure_differential"] = warnings->Cell_pressure_differential ? "WARNING!" : "no alarm";
  bms["Battery_Box_Over_Temp"] = warnings->BB_OT ? "WARNING!" : "no alarm";
  bms["battery_low_temp"] = warnings->battery_low_temp ? "WARNING!" : "no alarm";
  bms["monomer_Over_Voltage"] = warnings->monomer_OV ? "WARNING!" : "no alarm";
  bms["monomer_Under_Voltage"] = warnings->monomer_UV ? "WARNING!" : "no alarm";  
  bms["protection_309A"] = warnings->protection_309A ? "WARNING!" : "no alarm";
  bms["battery_conn_status"] = status->battery_conn_status ? "ON" : "OFF"; 

  String output;
  serializeJson(doc, output);
  Serial.println(output);
  return output;
}

void setup() { 
  Serial.begin(115200); 
  while(!Serial) { delay(10); }
  Serial2.begin(115200, SERIAL_8N1, S2_RX, S2_TX);
  JKmessenger.begin(115200);
}


void loop() {
  JKmessenger.setMOS_state(true, true); // enable charge and discharge of MOS
  JKmessenger.request_data();
  Pre_Charger.contactor_status() ? Serial.print("Pre-charging complete") : Serial.print("Pre-charging.");
  Serial.println(formatString());
}




