#include "displaycontrolframe.h"
#include "ui_displaycontrolframe.h"

DisplayControlFrame::DisplayControlFrame(QWidget *parent):QFrame(parent),
  ui(new Ui::DisplayControlFrame)
{
  ui->setupUi(this);
  connect(ui->scaleFitButton,&QAbstractButton::toggled,this,[=](bool checked){ if (checked) emit scale(0); });
  connect(ui->scale1Button,&QAbstractButton::toggled,this,[=](bool checked){ if (checked) emit scale(1); });
  connect(ui->scale2Button,&QAbstractButton::toggled,this,[=](bool checked){ if (checked) emit scale(2); });
  connect(ui->scale3Button,&QAbstractButton::toggled,this,[=](bool checked){ if (checked) emit scale(3); });
  connect(ui->brightnessSlider,&QSlider::valueChanged,this,[=](int p){ emit brighten(p); });
#if QT_VERSION < QT_VERSION_CHECK(6, 7, 0)
  connect(ui->annotationsBox,&QCheckBox::stateChanged,this,[=](int state){ emit overlayAnnotations(state==Qt::Checked); });
  connect(ui->gridBox,&QCheckBox::stateChanged,this,[=](int state){ emit overlayGrid(state==Qt::Checked); });
#else
  connect(ui->annotationsBox,&QCheckBox::checkStateChanged,this,[=](Qt::CheckState state){ emit overlayAnnotations(state==Qt::Checked); });
  connect(ui->gridBox,&QCheckBox::checkStateChanged,this,[=](Qt::CheckState state){ emit overlayGrid(state==Qt::Checked); });
#endif
  connect(ui->gridSpacingBox,&QSpinBox::valueChanged,this,[=](int v){ emit overlayGridSpacing(v*M_PI/180.0); });
}

DisplayControlFrame::~DisplayControlFrame()
{
  delete ui;
}

int DisplayControlFrame::getScale() const
{
  if (ui->scaleFitButton->isChecked()) return 0;
  if (ui->scale1Button->isChecked()) return 1;
  if (ui->scale2Button->isChecked()) return 2;
  if (ui->scale3Button->isChecked()) return 3;
  return 1;
}
