/*
 * @Author: your name
 * @Date: 2021-10-07 16:21:26
 * @LastEditTime: 2023-08-20 19:18:54
 * @LastEditors: Zhou Linjun 1799198652@qq.com
 * @Description: In User Settings Edit
 * @FilePath: \ABC\block\Speech recognition.js
 */
'use strict';
goog.provide('Blockly.Blocks.Speech recognition');
goog.require('Blockly.Blocks');
var YU_YIN=[["Turn on the light","1"],["Turn off the light", "2"],["Brighten it a little", "3"],["Dim it a little", "4"],["Turn on the fan", "5"],
["Turn off the fan", "6"],["Increase fan speed", "7"],["Decrease fan speed", "8"],["Water the plants", "9"],["Stop watering", "10"],
["Play music", "11"],["Stop music", "12"],["Turn on the red light", "13"],["Turn off the red light", "14"],["Turn on the green light", "15"],
["Turn off the green light", "16"],["Turn on the blue light", "17"],["Turn off the blue light", "18"],["Turn on the LED matrix", "19"],["Turn off the LED matrix", "20"],
["Someone is approaching", "21"],["Person moving away", "22"],["It's raining", "23"],["Stop the rain", "24"],["Move forward", "25"],
["Move backward", "26"],["Turn left", "27"],["Turn right", "28"],["Follow the line", "29"],["Follow me", "30"],
["Avoid obstacles", "31"],["Seek light", "32"],["Stop", "33"],["Start feeding", "34"],["Stop feeding", "35"],
["Turn on the color lights", "36"],["Turn off the color lights", "37"],["Turn on the buzzer", "38"],["Turn off the buzzer", "39"],["Increase the volume", "40"],["Decrease the volume", "41"]
,["Maximum volume", "42"],["Medium volume", "43"],["Minimum volume", "44"],["Increase the servo angle", "45"],["Decrease the servo angle", "46"]
,["What is the current temperature?", "47"],["What is the current humidity?", "48"],["What is the current rainfall?", "49"],["What is the current light intensity?", "50"],["What is the current soil moisture?", "51"]
,["What is the current water level?", "52"],["What time is it?", "53"],["What is the current distance?", "54"],["Power on", "55"],["Power off", "56"],["Open the window", "57"],["Close the window", "58"],["Open the door", "59"],["Close the door", "60"]
];
var YU_BO=[["The current temperature is", "1"],["degrees", "2"],["The current rainfall is percent", "3"],["The current humidity is percent", "4"],["The current light intensity is", "5"],
["The current soil moisture is percent", "6"],["The current water level is", "7"],["The current time is Beijing time", "8"],["The current distance is", "9"],["o'clock", "10"],
["minutes", "11"],["seconds", "12"],["o'clock sharp", "13"],["milliliters", "14"],["millimeters", "15"],["centimeters", "16"],
["meters", "17"],["kilometers", "18"]
];

Blockly.Blocks.yuyininit = {
  init: function() {
    this.setColour(120);
    this.appendDummyInput("")
      .appendField("Initialize speech recognition module")
	this.appendDummyInput("")
	    .appendField(new Blockly.FieldDropdown([["Software serial", "1"],["Hardware serial", "2"]]), "mode");
	this.appendDummyInput("")
      .appendField("RX is")
    this.appendValueInput("PIN1", Number)
        .setCheck(Number);
    this.appendDummyInput("")
      .appendField("TX is")
    this.appendValueInput("PIN2", Number)
      .setCheck(Number);
    this.setInputsInline(true);
    this.setPreviousStatement(true);
    this.setNextStatement(true);
  }
};

//Specific decimal command words
Blockly.Blocks.yuyinshibie = {
  init: function() {
    this.setColour(230);
    this.appendDummyInput("")
	    .appendField(new Blockly.FieldDropdown(YU_YIN), "PIN");
	this.appendDummyInput("")
		.appendField("Command")
    this.setOutput(true, Number);
	this.setInputsInline(true);
    this.setTooltip('Specific command words; requires flashing the specified firmware. Commands have been converted to decimal');
   // this.setPreviousStatement(true);
    //this.setNextStatement(true);
  }
};


//Recognized hexadecimal command words
Blockly.Blocks.yuyinshibie1 = {
  init: function() {
    this.setColour(120);
	this.appendValueInput("VALUE")
	    .setCheck(Number)
	    .appendField("Recognized")
	this.setOutput(true, Boolean);
	//this.setInputsInline(true);
    this.setTooltip('Recognizes specific command words. You can also set hexadecimal commands as needed, for example: 0x40');
  }
};






Blockly.Blocks.yuyinqinchu = {
  init: function() {
    this.setColour(120);
    this.appendDummyInput("")
	    .appendField("Clear recognition results")
    this.setInputsInline(true);
    this.setPreviousStatement(true);
    this.setNextStatement(true);
  }
};
Blockly.Blocks.yuyinshuaxin = {
  init: function() {
    this.setColour(120);
    this.appendDummyInput("")
	    .appendField("Refresh recognition results")
    this.setInputsInline(true);
    this.setPreviousStatement(true);
    this.setNextStatement(true);
  }
};
Blockly.Blocks.boxiaoshu = {
  init: function() {
    this.setColour(120);
    this.appendDummyInput("")
	    .appendField("Speak decimal")
    this.appendValueInput("XIAOSHU")
      .setCheck(null)
    this.setInputsInline(true);
    this.setPreviousStatement(true);
    this.setNextStatement(true);
  }
};
Blockly.Blocks.bozhenshu = {
  init: function() {
    this.setColour(120);
    this.appendDummyInput("")
	    .appendField("Speak integer")
    this.appendValueInput("ZHENSHU")
      .setCheck(null)
    this.setInputsInline(true);
    this.setPreviousStatement(true);
    this.setNextStatement(true);
  }
};
Blockly.Blocks.yuyinbobao = {
  init: function() {
    this.setColour(120);
    this.appendDummyInput("")
	    .appendField("Speak")
	    .appendField(new Blockly.FieldDropdown(YU_BO), "PIN3");
    this.setInputsInline(true);
   // this.setTooltip('');
   // this.setOutput(true, Boolean);
    // this.setTooltip('');
    this.setPreviousStatement(true);
    this.setNextStatement(true);
  }
};
