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
  connect(ui->rotationSpinner,&QSpinBox::valueChanged,this,[=](int a){ emit rotate(a); });
#if QT_VERSION < QT_VERSION_CHECK(6, 7, 0)
  connect(ui->flipXBox,&QCheckBox::stateChanged,this,[=](int state){ emit flipX(state==Qt::Checked); });
  connect(ui->flipYBox,&QCheckBox::stateChanged,this,[=](int state){ emit flipY(state==Qt::Checked); });
#else
  connect(ui->flipXBox,&QCheckBox::checkStateChanged,this,[=](Qt::CheckState state){ emit flipX(state==Qt::Checked); });
  connect(ui->flipYBox,&QCheckBox::checkStateChanged,this,[=](Qt::CheckState state){ emit flipY(state==Qt::Checked); });
#endif
  connect(ui->overlayBox,&QComboBox::currentIndexChanged,this,[=](int a){ emit overlayType((Overlay::Type)a); });
  connect(ui->overlayDeltaBox,&QSpinBox::valueChanged,this,[=](int a)
          {
            emit overlayDelta(a,static_cast<Overlay::Unit>(ui->overlayUnitBox->currentIndex())); }
          );
  connect(ui->overlayUnitBox,&QComboBox::currentIndexChanged,this,[=](int a)
          {
            emit overlayDelta(ui->overlayDeltaBox->value(),static_cast<Overlay::Unit>(a)); }
          );
  connect(ui->overlayAngleBox,&QDoubleSpinBox::valueChanged,this,[=](double a)
          {
            emit overlayAngle(a); }
          );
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
