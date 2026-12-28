#ifndef QTGAMEDIALOG_H
#define QTGAMEDIALOG_H

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#include <QDialog>
#pragma GCC diagnostic pop
#include "observer.h"
#include "option.h"
#include "character.h"

class QEventLoop;
namespace Ui { class QtGameDialog; }

class QtGameDialog : public QDialog, public Observer
{
  Q_OBJECT //!OCLINT

public:
  explicit QtGameDialog(QWidget *parent = 0);
  QtGameDialog(const QtGameDialog&) = delete;
  QtGameDialog& operator=(const QtGameDialog&) = delete;
  ~QtGameDialog();


protected:
  void closeEvent(QCloseEvent *) override;
  void keyPressEvent(QKeyEvent *) override;

private slots:
  void Start();

private:
  ///Is thrown when the window is closed, to stop the game that is played
  struct WindowIsClosed {};

  Ui::QtGameDialog *ui;

  ///Waits for a key or for some time, nullptr if there is no waiting
  QEventLoop * m_event_loop;

  bool m_is_closed;

  int m_key_pressed;

  std::vector<Option> m_options;

  ///Play background music in a loop
  void PlayMusic();

  ///Process events, such as pressed keys, until a key is pressed.
  ///Without 'n_msecs', wait for as long as it takes
  void WaitForKey(const int n_msecs = -1);

  void CharacterChanged(const Character& character) override;
  int GetNumberOfCharsPerLine() const noexcept override { return 2000000000; }

  void Wait() override;

  void ShowText(const std::string& text) override;
  Option RequestOption(const std::vector<Option>& options) override;
};

#endif // QTGAMEDIALOG_H
