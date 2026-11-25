object Form1: TForm1
  Left = 313
  Top = 99
  Width = 998
  Height = 677
  Cursor = crHourGlass
  Caption = 'Form1'
  Color = 15524326
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  OldCreateOrder = False
  OnCreate = FormCreate
  OnDestroy = FormDestroy
  PixelsPerInch = 96
  TextHeight = 13
  object Label6: TLabel
    Left = 420
    Top = 672
    Width = 565
    Height = 26
    Caption = '1. '#32173#25345#29575'=('#32317#36039#29986'/'#27424#27454')%100 '#65292#33509#32173#25345#29575#20302#26044'130%'#23559#24375#21046#28165#20489
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -20
    Font.Name = 'Yu Mincho Demibold'
    Font.Style = []
    ParentFont = False
  end
  object Label7: TLabel
    Left = 412
    Top = 640
    Width = 100
    Height = 32
    Caption = #12304#35498#26126#12305
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -25
    Font.Name = 'Yu Mincho Demibold'
    Font.Style = []
    ParentFont = False
  end
  object Label8: TLabel
    Left = 420
    Top = 704
    Width = 840
    Height = 26
    Caption = '2. '#27599#27425#36023#36067#23559#37196#25910'0.1425%'#25163#32396#36027#65292#20302#26044'20'#20803#23559#20197'20'#20803#35336#36027#65292#36067#20986#20132#26131#37329#38989#38656#21478#20184'0.3%'#20043#35657#20132#31237
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -20
    Font.Name = 'Yu Mincho Demibold'
    Font.Style = []
    ParentFont = False
  end
  object Label11: TLabel
    Left = 1096
    Top = 32
    Width = 81
    Height = 41
    AutoSize = False
    Caption = #25490#34892#27036
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -25
    Font.Name = 'Yu Mincho Demibold'
    Font.Style = []
    ParentFont = False
  end
  object Label12: TLabel
    Left = 40
    Top = 88
    Width = 81
    Height = 41
    AutoSize = False
    Caption = #26085#35468
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -25
    Font.Name = 'Yu Mincho Demibold'
    Font.Style = []
    ParentFont = False
  end
  object Label13: TLabel
    Left = 420
    Top = 736
    Width = 474
    Height = 26
    Caption = '3. '#20511#27454'/'#36024#27454#27599#27425#21516#37196#25910'20'#20803#36774#29702#65292#27599#26085#35352#24687#32047#21152'0.1%'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -20
    Font.Name = 'Yu Mincho Demibold'
    Font.Style = []
    ParentFont = False
  end
  object Panel3: TPanel
    Left = 32
    Top = 16
    Width = 297
    Height = 57
    Color = 14734532
    TabOrder = 0
    object LaRnd: TLabel
      Left = 96
      Top = 16
      Width = 153
      Height = 41
      AutoSize = False
      Caption = #26085' 0/50'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindow
      Font.Height = -25
      Font.Name = 'Yu Mincho Demibold'
      Font.Style = []
      ParentFont = False
    end
  end
  object Panel4: TPanel
    Left = 408
    Top = 504
    Width = 305
    Height = 121
    Color = clGray
    TabOrder = 1
    object Label1: TLabel
      Left = 16
      Top = 16
      Width = 57
      Height = 41
      AutoSize = False
      Caption = #35373#26377
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -25
      Font.Name = 'Yu Mincho Demibold'
      Font.Style = []
      ParentFont = False
    end
    object Label2: TLabel
      Left = 112
      Top = 16
      Width = 81
      Height = 41
      AutoSize = False
      Caption = #20491#23565#25163
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -25
      Font.Name = 'Yu Mincho Demibold'
      Font.Style = []
      ParentFont = False
    end
    object EdN: TEdit
      Left = 72
      Top = 16
      Width = 33
      Height = 40
      Color = clGray
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -25
      Font.Name = 'Yu Mincho Demibold'
      Font.Style = []
      ParentFont = False
      TabOrder = 0
      Text = '3'
    end
    object btnRst: TButton
      Left = 104
      Top = 64
      Width = 105
      Height = 41
      Caption = #20877' '#38283
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindow
      Font.Height = -20
      Font.Name = 'Yu Mincho Demibold'
      Font.Style = []
      ParentFont = False
      TabOrder = 1
      OnClick = btnRstClick
    end
  end
  object Panel5: TPanel
    Left = 752
    Top = 32
    Width = 305
    Height = 417
    Color = clBtnHighlight
    TabOrder = 2
    object Panel2: TPanel
      Left = 32
      Top = 216
      Width = 241
      Height = 185
      Color = 8454143
      TabOrder = 0
      object Label3: TLabel
        Left = 80
        Top = 16
        Width = 81
        Height = 41
        AutoSize = False
        Caption = 'BANK'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -25
        Font.Name = 'Yu Mincho Demibold'
        Font.Style = []
        ParentFont = False
      end
      object Label5: TLabel
        Left = 16
        Top = 128
        Width = 81
        Height = 41
        AutoSize = False
        Caption = '+10'#33836
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -25
        Font.Name = 'Yu Mincho Demibold'
        Font.Style = []
        ParentFont = False
      end
      object Label4: TLabel
        Left = 144
        Top = 128
        Width = 81
        Height = 41
        AutoSize = False
        Caption = '-10'#33836
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -25
        Font.Name = 'Yu Mincho Demibold'
        Font.Style = []
        ParentFont = False
      end
      object btnBrw: TButton
        Left = 48
        Top = 64
        Width = 57
        Height = 41
        Caption = #20511#36024
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Yu Mincho Demibold'
        Font.Style = []
        ParentFont = False
        TabOrder = 0
        OnClick = btnBrwClick
      end
      object btnRpy: TButton
        Left = 144
        Top = 64
        Width = 57
        Height = 41
        Caption = #36996#27454
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Yu Mincho Demibold'
        Font.Style = []
        ParentFont = False
        TabOrder = 1
        OnClick = btnRpyClick
      end
    end
    object Panel7: TPanel
      Left = 32
      Top = 16
      Width = 249
      Height = 185
      Color = 16249845
      TabOrder = 1
      object Label9: TLabel
        Left = 24
        Top = 128
        Width = 81
        Height = 41
        AutoSize = False
        Caption = #36023'10'#24373
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -25
        Font.Name = 'Yu Mincho Demibold'
        Font.Style = []
        ParentFont = False
      end
      object Label10: TLabel
        Left = 144
        Top = 128
        Width = 81
        Height = 41
        AutoSize = False
        Caption = #36023'10'#24373
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -25
        Font.Name = 'Yu Mincho Demibold'
        Font.Style = []
        ParentFont = False
      end
      object cbStk: TComboBox
        Left = 48
        Top = 24
        Width = 145
        Height = 28
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Yu Mincho Demibold'
        Font.Style = []
        ItemHeight = 20
        ParentFont = False
        TabOrder = 0
        Text = 'cbStk'
      end
      object btnBuy: TButton
        Left = 32
        Top = 72
        Width = 57
        Height = 41
        Caption = #36092#20837
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Yu Mincho Demibold'
        Font.Style = []
        ParentFont = False
        TabOrder = 1
        OnClick = btnBuyClick
      end
      object btnSell: TButton
        Left = 144
        Top = 72
        Width = 59
        Height = 41
        Caption = #36067#20986
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Yu Mincho Demibold'
        Font.Style = []
        ParentFont = False
        TabOrder = 2
        OnClick = btnSellClick
      end
    end
  end
  object Panel6: TPanel
    Left = 408
    Top = 192
    Width = 305
    Height = 305
    Color = 15791866
    TabOrder = 3
    object LaCash: TLabel
      Left = 24
      Top = 24
      Width = 265
      Height = 41
      AutoSize = False
      Caption = 'BANK'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -20
      Font.Name = 'Yu Mincho Demibold'
      Font.Style = []
      ParentFont = False
    end
    object LaStk: TLabel
      Left = 24
      Top = 80
      Width = 265
      Height = 41
      AutoSize = False
      Caption = 'BANK'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -20
      Font.Name = 'Yu Mincho Demibold'
      Font.Style = []
      ParentFont = False
    end
    object LaDebt: TLabel
      Left = 24
      Top = 136
      Width = 265
      Height = 41
      AutoSize = False
      Caption = 'BANK'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -20
      Font.Name = 'Yu Mincho Demibold'
      Font.Style = []
      ParentFont = False
    end
    object LaEq: TLabel
      Left = 24
      Top = 192
      Width = 265
      Height = 41
      AutoSize = False
      Caption = 'BANK'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -20
      Font.Name = 'Yu Mincho Demibold'
      Font.Style = []
      ParentFont = False
    end
    object LaMnt: TLabel
      Left = 24
      Top = 248
      Width = 265
      Height = 41
      AutoSize = False
      Caption = 'BANK'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -20
      Font.Name = 'Yu Mincho Demibold'
      Font.Style = []
      ParentFont = False
    end
  end
  object LbLog: TListBox
    Left = 32
    Top = 144
    Width = 353
    Height = 577
    Color = 13951440
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Yu Mincho Demibold'
    Font.Style = []
    ItemHeight = 21
    ParentFont = False
    TabOrder = 4
  end
  object Panel8: TPanel
    Left = 800
    Top = 528
    Width = 193
    Height = 81
    Color = 7168107
    TabOrder = 5
  end
  object LbRank: TListBox
    Left = 1080
    Top = 80
    Width = 257
    Height = 609
    Color = 15849448
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -20
    Font.Name = 'Yu Mincho Demibold'
    Font.Style = []
    ItemHeight = 26
    ParentFont = False
    TabOrder = 6
  end
  object btnNext: TButton
    Left = 848
    Top = 552
    Width = 81
    Height = 41
    Caption = #27425' '#26085
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -15
    Font.Name = 'Yu Mincho Demibold'
    Font.Style = []
    ParentFont = False
    TabOrder = 7
    OnClick = btnNextClick
  end
  object LbPrice: TListBox
    Left = 408
    Top = 32
    Width = 297
    Height = 129
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -25
    Font.Name = 'Yu Mincho Demibold'
    Font.Style = []
    ItemHeight = 32
    ParentFont = False
    TabOrder = 8
  end
end
