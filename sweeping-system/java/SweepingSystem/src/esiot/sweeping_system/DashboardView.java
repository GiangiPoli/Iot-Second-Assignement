package esiot.sweeping_system;

import java.awt.BorderLayout;
import java.awt.Dimension;
import java.awt.Graphics;
import java.awt.Graphics2D;
import java.awt.LayoutManager;
import java.awt.RenderingHints;
import java.awt.Toolkit;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import java.awt.event.WindowAdapter;
import java.awt.event.WindowEvent;
import java.util.LinkedList;

import javax.swing.*;
import javax.swing.table.DefaultTableModel;

class DashboardView extends JFrame implements ActionListener  {

	/*
	 * Lo start e stop servono per la parte opzionale (SE LA VOGLIAMO FARE) 
	*/
	private JButton start;
	private JButton stop;


	private JLabel stateLabel = new JLabel();
	private DefaultTableModel tableModel = 
		new DefaultTableModel(new Object[]{"Settore", "Oggetto", "Distanza (m)"}, 0);
	private final int N = 6;
	
	private DashboardController controller;	
	private Dimension screen = Toolkit.getDefaultToolkit().getScreenSize();
	
	public DashboardView(){
		super(".:: Sweeping System ::.");
		this.setResizable(true );
		
		for(int i = 0; i < N; i++){tableModel.addRow(new Object[]{i+1, "--", "--"});}
		JTable table = new JTable(tableModel); 
		table.setFillsViewportHeight(true);
		JScrollPane scrollPane = new JScrollPane(table);

		JPanel mainPanel = new JPanel();
		mainPanel.setLayout(new BorderLayout());

		stateLabel.setText("State: IDEAL");

		JPanel buttonPanel = new JPanel();
		start = new JButton("Start");
		start.setEnabled(false);
		start.addActionListener(this);
		stop = new JButton("Stop");
		stop.setEnabled(false);
		stop.addActionListener(this);
		buttonPanel.setLayout(new BoxLayout(buttonPanel, BoxLayout.X_AXIS));	    
		buttonPanel.add(stop);
		buttonPanel.add(start);

        mainPanel.setPreferredSize(new Dimension(
            (int) (screen.width * 0.7),
            (int) (screen.height * 0.6)
        ));

		mainPanel.add(scrollPane, BorderLayout.CENTER);
		mainPanel.add(buttonPanel, BorderLayout.SOUTH);
		mainPanel.add(stateLabel, BorderLayout.EAST);
        this.setLayout(new BorderLayout());
        this.add(mainPanel, BorderLayout.CENTER);
        this.pack();
		this.setLocationRelativeTo(null);

		
		addWindowListener(new WindowAdapter(){
			public void windowClosing(WindowEvent ev){
				System.exit(-1);
			}
		});
	}
	
	public void display() {
		/**
		 * SwingUtilities.invokeLater(() -> {...} è un modo per dire a Java "non modificare la grafica 
		 * da questo thread secondario; metti in coda l'aggiornamento ed eseguilo sul thread grafico di Swing".
		 */
		SwingUtilities.invokeLater(() -> {
			this.setVisible(true);
		});
	}

	public void registerController(DashboardController contr){
		this.controller = contr;
	}
	
	public void actionPerformed(ActionEvent ev){
		  try {
			  /*
			  if (ev.getSource() == ...){
			  */ 
		  } catch (Exception ex){
			  ex.printStackTrace();

		  }
	}

	public void updateState(String state){
		SwingUtilities.invokeLater(() -> {
			stateLabel.setText("State: " + state);
		});
	}

	public void updateSector(int sector, double distance){
		SwingUtilities.invokeLater(() -> {
			if(distance >= 0){
				tableModel.setValueAt("SI", sector, 1);
				tableModel.setValueAt(distance, sector, 2);
			} else {
				tableModel.setValueAt("NO", sector, 1);
				tableModel.setValueAt("--", sector, 2);
			}
		});
	}

	public void resetSectors(){
		SwingUtilities.invokeLater(() -> {
			for(int i=0; i<N; i++){
				tableModel.setValueAt("--", i, 1);
				tableModel.setValueAt("--", i, 2);
			}
		});
	}
}
