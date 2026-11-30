object frmHcSr04: TfrmHcSr04
  Left = 0
  Top = 0
  Caption = 'HC-SR04 / GPIO'
  ClientHeight = 400
  ClientWidth = 644
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  DesignSize = (
    644
    400)
  PixelsPerInch = 96
  TextHeight = 13
  object lblDistance: TLabel
    Left = 8
    Top = 178
    Width = 628
    Height = 36
    Anchors = [akLeft, akTop, akRight]
    AutoSize = False
    Caption = '---'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -28
    Font.Name = 'Courier New'
    Font.Style = [fsBold]
    ParentFont = False
  end
  object lblStatus: TLabel
    Left = 9
    Top = 222
    Width = 3
    Height = 13
  end
  object lblInfo: TLabel
    Left = 9
    Top = 241
    Width = 3
    Height = 13
  end
  object memInfo: TMemo
    Left = 8
    Top = 8
    Width = 628
    Height = 46
    TabStop = False
    Anchors = [akLeft, akTop, akRight]
    Color = clBtnFace
    Lines.Strings = (
      
        'HC-SR04 ultrasonic distance sensor, trigger/echo interface. Conn' +
        'ection: CH341A SPI CLK -> Trig, SPI MISO <- '
      'Echo.'
      'This module might need 5V, but mine worked with 3.3V.')
    ReadOnly = True
    ScrollBars = ssVertical
    TabOrder = 0
  end
  object gbSettings: TGroupBox
    Left = 8
    Top = 60
    Width = 628
    Height = 72
    Anchors = [akLeft, akTop, akRight]
    Caption = 'Settings'
    TabOrder = 1
    object lblDelay: TLabel
      Left = 12
      Top = 21
      Width = 85
      Height = 13
      Caption = 'Sample delay (us)'
    end
    object lblRange: TLabel
      Left = 200
      Top = 21
      Width = 3
      Height = 13
    end
    object lblAverage: TLabel
      Left = 12
      Top = 46
      Width = 98
      Height = 13
      Caption = 'Averaging (samples)'
    end
    object cbDelay: TComboBox
      Left = 120
      Top = 17
      Width = 60
      Height = 21
      Style = csDropDownList
      ItemHeight = 13
      ItemIndex = 3
      TabOrder = 0
      Text = '40'
      OnChange = SettingChanged
      Items.Strings = (
        '10'
        '20'
        '30'
        '40'
        '50'
        '63')
    end
    object cbAverage: TComboBox
      Left = 120
      Top = 42
      Width = 60
      Height = 21
      Style = csDropDownList
      ItemHeight = 13
      ItemIndex = 2
      TabOrder = 1
      Text = '4'
      OnChange = SettingChanged
      Items.Strings = (
        '1'
        '2'
        '4'
        '8'
        '16')
    end
  end
  object btnRead: TButton
    Left = 8
    Top = 142
    Width = 100
    Height = 28
    Caption = 'Read'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 2
    OnClick = btnReadClick
  end
  object chbAutoRead: TCheckBox
    Left = 120
    Top = 147
    Width = 200
    Height = 17
    Caption = 'continuous reading'
    TabOrder = 3
    OnClick = chbAutoReadClick
  end
  object gbCalibration: TGroupBox
    Left = 8
    Top = 264
    Width = 628
    Height = 52
    Anchors = [akLeft, akTop, akRight]
    Caption = 'Calibration (target at a measured distance)'
    TabOrder = 4
    object lblKnown: TLabel
      Left = 12
      Top = 23
      Width = 65
      Height = 13
      Caption = 'Distance (cm)'
    end
    object edKnown: TEdit
      Left = 90
      Top = 19
      Width = 60
      Height = 21
      TabOrder = 0
      Text = '50'
      OnChange = SettingChanged
    end
    object btnCalibrate: TButton
      Left = 160
      Top = 16
      Width = 100
      Height = 27
      Caption = 'Calibrate'
      TabOrder = 1
      OnClick = btnCalibrateClick
    end
    object btnResetCal: TButton
      Left = 270
      Top = 16
      Width = 110
      Height = 27
      Caption = 'Clear calibration'
      TabOrder = 2
      OnClick = btnResetCalClick
    end
  end
  object tmrAutoRead: TTimer
    Enabled = False
    Interval = 100
    OnTimer = tmrAutoReadTimer
    Left = 336
    Top = 144
  end
end
