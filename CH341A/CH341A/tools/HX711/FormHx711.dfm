object frmHx711: TfrmHx711
  Left = 0
  Top = 0
  Caption = 'HX711 weight scale'
  ClientHeight = 450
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
    450)
  PixelsPerInch = 96
  TextHeight = 13
  object lblWeight: TLabel
    Left = 8
    Top = 178
    Width = 628
    Height = 68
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
  object lblKnown: TLabel
    Left = 120
    Top = 295
    Width = 67
    Height = 13
    Caption = 'Known weight'
  end
  object lblInfo: TLabel
    Left = 9
    Top = 270
    Width = 3
    Height = 13
  end
  object lblStatus: TLabel
    Left = 9
    Top = 251
    Width = 3
    Height = 13
  end
  object memInfo: TMemo
    Left = 8
    Top = 8
    Width = 628
    Height = 33
    TabStop = False
    Anchors = [akLeft, akTop, akRight]
    Color = clBtnFace
    Lines.Strings = (
      
        'HX711 load cell amplifier + ADC. Connection: CH341A SPI CLK -> H' +
        'X711 PD_SCK, SPI MISO -> DOUT, 3.3 V logic.'
      
        'Use tare (zero) and calibration functions to convert ADC value t' +
        'o weight.')
    ReadOnly = True
    ScrollBars = ssVertical
    TabOrder = 0
  end
  object btnTare: TButton
    Left = 9
    Top = 287
    Width = 100
    Height = 28
    Caption = 'Tare (zero)'
    TabOrder = 1
    OnClick = btnTareClick
  end
  object edKnown: TEdit
    Left = 200
    Top = 291
    Width = 80
    Height = 21
    TabOrder = 2
    Text = '100'
    OnChange = SettingChanged
  end
  object btnCalibrate: TButton
    Left = 290
    Top = 287
    Width = 100
    Height = 28
    Caption = 'Calibrate'
    TabOrder = 3
    OnClick = btnCalibrateClick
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
    TabOrder = 7
    OnClick = btnReadClick
  end
  object chbAutoRead: TCheckBox
    Left = 120
    Top = 147
    Width = 200
    Height = 17
    Caption = 'continuous reading'
    TabOrder = 4
    OnClick = chbAutoReadClick
  end
  object btnResetCal: TButton
    Left = 412
    Top = 287
    Width = 130
    Height = 28
    Caption = 'Clear tare / calibration'
    TabOrder = 5
    OnClick = btnResetCalClick
  end
  object gbSettings: TGroupBox
    Left = 8
    Top = 47
    Width = 628
    Height = 90
    Anchors = [akLeft, akTop, akRight]
    Caption = 'Settings'
    TabOrder = 6
    object lblGain: TLabel
      Left = 12
      Top = 19
      Width = 69
      Height = 13
      Caption = 'Channel / gain'
    end
    object lblUnit: TLabel
      Left = 12
      Top = 44
      Width = 19
      Height = 13
      Caption = 'Unit'
    end
    object lblDecimals: TLabel
      Left = 160
      Top = 44
      Width = 41
      Height = 13
      Caption = 'Decimals'
    end
    object lblAverage: TLabel
      Left = 320
      Top = 19
      Width = 98
      Height = 13
      Caption = 'Averaging (samples)'
    end
    object cbGain: TComboBox
      Left = 90
      Top = 15
      Width = 200
      Height = 21
      Style = csDropDownList
      ItemHeight = 13
      ItemIndex = 0
      TabOrder = 0
      Text = 'A, gain 128 (25 clocks)'
      OnChange = SettingChanged
      Items.Strings = (
        'A, gain 128 (25 clocks)'
        'B, gain 32 (26 clocks)'
        'A, gain 64 (27 clocks)')
    end
    object edUnit: TEdit
      Left = 90
      Top = 40
      Width = 50
      Height = 21
      TabOrder = 1
      Text = 'g'
      OnChange = SettingChanged
    end
    object cbDecimals: TComboBox
      Left = 215
      Top = 40
      Width = 60
      Height = 21
      Style = csDropDownList
      ItemHeight = 13
      ItemIndex = 1
      TabOrder = 2
      Text = '1'
      OnChange = SettingChanged
      Items.Strings = (
        '0'
        '1'
        '2'
        '3')
    end
    object cbAverage: TComboBox
      Left = 430
      Top = 15
      Width = 60
      Height = 21
      Style = csDropDownList
      ItemHeight = 13
      ItemIndex = 2
      TabOrder = 3
      Text = '4'
      OnChange = SettingChanged
      Items.Strings = (
        '1'
        '2'
        '4'
        '8'
        '16'
        '32')
    end
    object chbInvert: TCheckBox
      Left = 12
      Top = 65
      Width = 290
      Height = 17
      Caption = 'Invert polarity (signal+/- swapped)'
      TabOrder = 4
      OnClick = SettingChanged
    end
  end
  object gbSets: TGroupBox
    Left = 9
    Top = 322
    Width = 628
    Height = 50
    Anchors = [akLeft, akTop, akRight]
    Caption = 'Calibration sets (e.g. one per load cell)'
    TabOrder = 8
    object lblSetName: TLabel
      Left = 214
      Top = 23
      Width = 27
      Height = 13
      Caption = 'Name'
    end
    object cbSet: TComboBox
      Left = 12
      Top = 19
      Width = 181
      Height = 21
      Style = csDropDownList
      ItemHeight = 13
      TabOrder = 0
      OnChange = cbSetChange
    end
    object edSetName: TEdit
      Left = 254
      Top = 19
      Width = 91
      Height = 21
      TabOrder = 1
    end
    object btnLoadSet: TButton
      Left = 351
      Top = 16
      Width = 75
      Height = 25
      Hint = 'Use the stored calibration (tare, scale, unit, gain, polarity)'
      Caption = 'Load'
      ParentShowHint = False
      ShowHint = True
      TabOrder = 2
      OnClick = btnLoadSetClick
    end
    object btnStoreSet: TButton
      Left = 436
      Top = 16
      Width = 75
      Height = 25
      Hint = 
        'Store the current calibration (tare, scale, unit, gain, polarity' +
        ') in the selected set'
      Caption = 'Store'
      ParentShowHint = False
      ShowHint = True
      TabOrder = 3
      OnClick = btnStoreSetClick
    end
  end
  object tmrAutoRead: TTimer
    Enabled = False
    Interval = 200
    OnTimer = tmrAutoReadTimer
    Left = 336
    Top = 144
  end
end
