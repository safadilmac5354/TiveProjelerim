/*
 * Created by SharpDevelop.
 * User: SAFA DİLMAÇ
 * Date: 1.12.2026
 * Time: 13:28
 * 
 * To change this template use Tools | Options | Coding | Edit Standard Headers.
 */
namespace Odev_4
{
	partial class MainForm
	{
		/// <summary>
		/// Designer variable used to keep track of non-visual components.
		/// </summary>
		private System.ComponentModel.IContainer components = null;
		
		/// <summary>
		/// Disposes resources used by the form.
		/// </summary>
		/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		protected override void Dispose(bool disposing)
		{
			if (disposing) {
				if (components != null) {
					components.Dispose();
				}
			}
			base.Dispose(disposing);
		}
		
		/// <summary>
		/// This method is required for Windows Forms designer support.
		/// Do not change the method contents inside the source code editor. The Forms designer might
		/// not be able to load this method if it was changed manually.
		/// </summary>
		private void InitializeComponent()
		{
			this.components = new System.ComponentModel.Container();
			this.cmbPort = new System.Windows.Forms.ComboBox();
			this.btnBaglan = new System.Windows.Forms.Button();
			this.txtSaat = new System.Windows.Forms.TextBox();
			this.btnGonder = new System.Windows.Forms.Button();
			this.button2 = new System.Windows.Forms.Button();
			this.btnPcSaati = new System.Windows.Forms.Button();
			this.serialPort1 = new System.IO.Ports.SerialPort(this.components);
			this.txtMetin = new System.Windows.Forms.TextBox();
			this.btnMetinGonder = new System.Windows.Forms.Button();
			this.serialPortReceive = new System.Windows.Forms.TextBox();
			this.SuspendLayout();
			// 
			// cmbPort
			// 
			this.cmbPort.FormattingEnabled = true;
			this.cmbPort.Location = new System.Drawing.Point(69, 50);
			this.cmbPort.Name = "cmbPort";
			this.cmbPort.Size = new System.Drawing.Size(121, 24);
			this.cmbPort.TabIndex = 0;
			this.cmbPort.SelectedIndexChanged += new System.EventHandler(this.ComboBox1SelectedIndexChanged);
			// 
			// btnBaglan
			// 
			this.btnBaglan.Location = new System.Drawing.Point(69, 80);
			this.btnBaglan.Name = "btnBaglan";
			this.btnBaglan.Size = new System.Drawing.Size(121, 38);
			this.btnBaglan.TabIndex = 1;
			this.btnBaglan.Text = "Bağlan";
			this.btnBaglan.UseVisualStyleBackColor = true;
			this.btnBaglan.Click += new System.EventHandler(this.BtnBaglanClick);
			// 
			// txtSaat
			// 
			this.txtSaat.Location = new System.Drawing.Point(90, 257);
			this.txtSaat.Name = "txtSaat";
			this.txtSaat.Size = new System.Drawing.Size(100, 22);
			this.txtSaat.TabIndex = 2;
			this.txtSaat.Text = "23:59:50";
			this.txtSaat.TextChanged += new System.EventHandler(this.TxtSaatTextChanged);
			// 
			// btnGonder
			// 
			this.btnGonder.Location = new System.Drawing.Point(77, 211);
			this.btnGonder.Name = "btnGonder";
			this.btnGonder.Size = new System.Drawing.Size(113, 31);
			this.btnGonder.TabIndex = 3;
			this.btnGonder.Text = "Saati Gönder";
			this.btnGonder.UseVisualStyleBackColor = true;
			this.btnGonder.Click += new System.EventHandler(this.BtnGonderClick);
			// 
			// button2
			// 
			this.button2.Location = new System.Drawing.Point(385, 196);
			this.button2.Name = "button2";
			this.button2.Size = new System.Drawing.Size(8, 8);
			this.button2.TabIndex = 4;
			this.button2.Text = "button2";
			this.button2.UseVisualStyleBackColor = true;
			// 
			// btnPcSaati
			// 
			this.btnPcSaati.Location = new System.Drawing.Point(69, 180);
			this.btnPcSaati.Name = "btnPcSaati";
			this.btnPcSaati.Size = new System.Drawing.Size(140, 24);
			this.btnPcSaati.TabIndex = 5;
			this.btnPcSaati.Text = "PC Saatini Gönder";
			this.btnPcSaati.UseVisualStyleBackColor = true;
			this.btnPcSaati.Click += new System.EventHandler(this.BtnPcSaatiClick);
			// 
			// serialPort1
			// 
			this.serialPort1.DataReceived += new System.IO.Ports.SerialDataReceivedEventHandler(this.SerialPort1DataReceived);
			// 
			// txtMetin
			// 
			this.txtMetin.Location = new System.Drawing.Point(284, 107);
			this.txtMetin.Name = "txtMetin";
			this.txtMetin.Size = new System.Drawing.Size(109, 22);
			this.txtMetin.TabIndex = 6;
			this.txtMetin.Text = "MERHABA";
			// 
			// btnMetinGonder
			// 
			this.btnMetinGonder.Location = new System.Drawing.Point(284, 135);
			this.btnMetinGonder.Name = "btnMetinGonder";
			this.btnMetinGonder.Size = new System.Drawing.Size(109, 23);
			this.btnMetinGonder.TabIndex = 7;
			this.btnMetinGonder.Text = "Yazıyı Gönder";
			this.btnMetinGonder.UseVisualStyleBackColor = true;
			this.btnMetinGonder.Click += new System.EventHandler(this.BtnMetinGonderClick);
			// 
			// serialPortReceive
			// 
			this.serialPortReceive.Location = new System.Drawing.Point(254, 50);
			this.serialPortReceive.Name = "serialPortReceive";
			this.serialPortReceive.Size = new System.Drawing.Size(197, 22);
			this.serialPortReceive.TabIndex = 8;
			this.serialPortReceive.TextChanged += new System.EventHandler(this.SerialPortReceiveTextChanged);
			// 
			// MainForm
			// 
			this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.ClientSize = new System.Drawing.Size(741, 326);
			this.Controls.Add(this.serialPortReceive);
			this.Controls.Add(this.btnMetinGonder);
			this.Controls.Add(this.txtMetin);
			this.Controls.Add(this.btnPcSaati);
			this.Controls.Add(this.button2);
			this.Controls.Add(this.btnGonder);
			this.Controls.Add(this.txtSaat);
			this.Controls.Add(this.btnBaglan);
			this.Controls.Add(this.cmbPort);
			this.Name = "MainForm";
			this.Text = "Odev_4";
			this.ResumeLayout(false);
			this.PerformLayout();
		}
		private System.Windows.Forms.TextBox serialPortReceive;
		private System.Windows.Forms.Button btnMetinGonder;
		private System.Windows.Forms.TextBox txtMetin;
		private System.IO.Ports.SerialPort serialPort1;
		private System.Windows.Forms.Button btnPcSaati;
		private System.Windows.Forms.Button button2;
		private System.Windows.Forms.Button btnGonder;
		private System.Windows.Forms.TextBox txtSaat;
		private System.Windows.Forms.Button btnBaglan;
		private System.Windows.Forms.ComboBox cmbPort;
	}
}
