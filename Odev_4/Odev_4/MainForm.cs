using System;
using System.IO.Ports;
using System.Windows.Forms;

namespace Odev_4
{
    public partial class MainForm : Form
    {
        public MainForm()
        {
            InitializeComponent();
            cmbPort.Items.AddRange(SerialPort.GetPortNames());
            if (cmbPort.Items.Count > 0)
                cmbPort.SelectedIndex = 0;
        }

        void BtnBaglanClick(object sender, EventArgs e)
        {
            try
            {
                if (!serialPort1.IsOpen)
                {
                    if (cmbPort.SelectedItem == null)
                    {
                        MessageBox.Show("COM port seçin.");
                        return;
                    }
                    serialPort1.PortName = cmbPort.SelectedItem.ToString();
                    serialPort1.BaudRate = 9600;
                    serialPort1.Open();
                    btnBaglan.Text = "Kes";
                }
                else
                {
                    serialPort1.Close();
                    btnBaglan.Text = "Bağlan";
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show("Hata: " + ex.Message);
            }
        }

        void BtnGonderClick(object sender, EventArgs e)
        {
            if (serialPort1.IsOpen)
            {
                string saatVerisi = "#" + txtSaat.Text.Trim().TrimStart('#');
                serialPort1.WriteLine(saatVerisi);
            }
            else
            {
                MessageBox.Show("Önce COM porta bağlanın!");
            }
        }

        void BtnPcSaatiClick(object sender, EventArgs e)
        {
            if (serialPort1.IsOpen)
            {
                string simdi = DateTime.Now.ToString("HH:mm:ss");
                txtSaat.Text = simdi;
                serialPort1.WriteLine("#" + simdi);
            }
            else
            {
                MessageBox.Show("Önce COM porta bağlanın!");
            }
        }

        void BtnMetinGonderClick(object sender, EventArgs e)
        {
            if (serialPort1.IsOpen)
            {
                string metin = txtMetin.Text.Trim().TrimStart('#')
                    .Replace('ç', 'c').Replace('Ç', 'C')
                    .Replace('ğ', 'g').Replace('Ğ', 'G')
                    .Replace('ı', 'i').Replace('İ', 'I')
                    .Replace('ö', 'o').Replace('Ö', 'O')
                    .Replace('ş', 's').Replace('Ş', 'S')
                    .Replace('ü', 'u').Replace('Ü', 'U');

                if (metin.Length > 16)
                    metin = metin.Substring(0, 16);

                if (metin.Length > 0)
                    serialPort1.WriteLine(metin);
            }
            else
            {
                MessageBox.Show("Önce COM porta bağlanın!");
            }
        }

        void SerialPort1DataReceived(object sender, SerialDataReceivedEventArgs e)
        {
            try
            {
                string line = serialPort1.ReadLine().Trim();
                this.BeginInvoke(new MethodInvoker(delegate {
                    serialPortReceive.Text = line;
                }));
            }
            catch { }
        }

        void SerialPortReceiveTextChanged(object sender, EventArgs e)
        {
        }

        void ComboBox1SelectedIndexChanged(object sender, EventArgs e)
        {
        }

        void TxtSaatTextChanged(object sender, EventArgs e)
        {
        }
    }
}