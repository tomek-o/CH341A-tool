object frmHcSr04I2C: TfrmHcSr04I2C
  Left = 0
  Top = 0
  Caption = 'HC-SR04 / I2C'
  ClientHeight = 320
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
    320)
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
    Height = 41
    TabStop = False
    Anchors = [akLeft, akTop, akRight]
    Color = clBtnFace
    Lines.Strings = (
      
        'HC-SR04 with RCWL-9300D / RCWL-9610 controller in I2C mode (sele' +
        'ct it with the M1/M2 or R4/R5 pads as printed on the '
      'PCB).')
    ReadOnly = True
    ScrollBars = ssVertical
    TabOrder = 0
  end
  object gbSettings: TGroupBox
    Left = 8
    Top = 55
    Width = 628
    Height = 72
    Anchors = [akLeft, akTop, akRight]
    Caption = 'Settings'
    TabOrder = 1
    object lblAddress: TLabel
      Left = 12
      Top = 21
      Width = 91
      Height = 13
      Caption = 'I2C address (7-bit)'
    end
    object lblWait: TLabel
      Left = 228
      Top = 21
      Width = 112
      Height = 13
      Caption = 'Measurement time (ms)'
    end
    object lblAverage: TLabel
      Left = 12
      Top = 46
      Width = 98
      Height = 13
      Caption = 'Averaging (samples)'
    end
    object cbAddress: TComboBox
      Left = 120
      Top = 17
      Width = 84
      Height = 21
      Style = csDropDownList
      DropDownCount = 16
      ItemHeight = 13
      TabOrder = 0
      OnChange = SettingChanged
    end
    object cbWait: TComboBox
      Left = 346
      Top = 17
      Width = 60
      Height = 21
      Style = csDropDownList
      ItemHeight = 13
      ItemIndex = 1
      TabOrder = 1
      Text = '120'
      OnChange = SettingChanged
      Items.Strings = (
        '100'
        '120'
        '150'
        '200')
    end
    object cbAverage: TComboBox
      Left = 120
      Top = 42
      Width = 60
      Height = 21
      Style = csDropDownList
      ItemHeight = 13
      ItemIndex = 0
      TabOrder = 2
      Text = '1'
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
  object tmrStep: TTimer
    Enabled = False
    Interval = 120
    OnTimer = tmrStepTimer
    Left = 336
    Top = 144
  end
end
