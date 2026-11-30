//---------------------------------------------------------------------------

#ifndef FormHcSr04I2CH
#define FormHcSr04I2CH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
#include <stdint.h>
#include <deque>
//---------------------------------------------------------------------------
/** HC-SR04 variants with an RCWL-9300D / RCWL-9610 controller in I2C mode (mode selected with
	the M1/M2 pads, Trig = SCL, Echo = SDA). Protocol: write 0x01 to address 0x57 to start
	a measurement, wait about 100...150 ms, read 3 bytes = distance in um, MSB first.
	The wait runs on a timer, so the window is not blocked. Settings are kept in
	appSettings.hcsr04 (i2c* fields of HcSr04Conf).
*/
class TfrmHcSr04I2C : public TForm
{
__published:	// IDE-managed Components
	TMemo *memInfo;
	TGroupBox *gbSettings;
	TLabel *lblAddress;
	TComboBox *cbAddress;
	TLabel *lblWait;
	TComboBox *cbWait;
	TLabel *lblAverage;
	TComboBox *cbAverage;
	TButton *btnRead;
	TCheckBox *chbAutoRead;
	TLabel *lblDistance;
	TLabel *lblStatus;
	TLabel *lblInfo;
	TTimer *tmrStep;
	void __fastcall btnReadClick(TObject *Sender);
	void __fastcall chbAutoReadClick(TObject *Sender);
	void __fastcall tmrStepTimer(TObject *Sender);
	void __fastcall SettingChanged(TObject *Sender);
private:	// User declarations
	enum State
	{
		ST_IDLE,
		ST_START,	///< send the start command on the next timer tick
		ST_READ		///< start command sent, read the result on the next timer tick
	};
	State state;
	unsigned int remaining;			///< measurements left for a single (averaged) reading
	std::deque<uint32_t> window;	///< last distances in um (averaging window)
	double lastUm;
	bool haveValue;
	bool loading;

	bool Address(uint8_t &address);
	unsigned int WaitMs(void) const;
	unsigned int AverageCount(void) const;
	void Start(void);
	void ReadResult(void);
	void Next(void);
	void RefreshGui(void);
	void LoadSettings(void);
	void SaveSettings(void);
public:		// User declarations
	__fastcall TfrmHcSr04I2C(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmHcSr04I2C *frmHcSr04I2C;
//---------------------------------------------------------------------------
#endif
