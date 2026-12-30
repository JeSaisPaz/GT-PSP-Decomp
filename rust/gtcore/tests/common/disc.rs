//! A made-up PlayStation 2 disc image: a volume descriptor, one folder, SYSTEM.CNF, a program and a volume.
#![allow(dead_code)] // each test program uses its part

const SECTOR: usize = 2048;

#[derive(Clone)]
pub struct Made {
    pub volume_name: &'static str,
    pub boot: &'static str,
    pub version: &'static str,
    pub program: Vec<u8>,
    pub volume: Vec<u8>,
}

impl Made {
    pub fn game() -> Self {
        Made {
            volume_name: "GRANTURISMO3",
            boot: "SCES_502.94",
            version: "2.00",
            program: (0..5000u32).map(|n| n as u8).collect(),
            volume: (0..200_000u32).map(|n| (n / 7) as u8).collect(),
        }
    }

    pub fn image(&self) -> Vec<u8> {
        let cnf = format!(
            "BOOT2 = cdrom0:\\{};1\r\nVER = {}\r\nVMODE = PAL\r\n",
            self.boot, self.version
        );
        let files: [(&str, &[u8]); 3] = [
            ("SYSTEM.CNF", cnf.as_bytes()),
            (self.boot, &self.program),
            ("GAME.VOL", &self.volume),
        ];
        let record = |name: &[u8], sector: usize, length: usize, folder: bool| {
            let mut record = vec![0u8; (33 + name.len() + 1) & !1];
            record[0] = record.len() as u8;
            record[2..6].copy_from_slice(&(sector as u32).to_le_bytes());
            record[10..14].copy_from_slice(&(length as u32).to_le_bytes());
            record[25] = if folder { 2 } else { 0 };
            record[32] = name.len() as u8;
            record[33..33 + name.len()].copy_from_slice(name);
            record
        };
        let root = record(&[0], 18, SECTOR, true);
        let mut folder = [root.clone(), record(&[1], 18, SECTOR, true)].concat();
        let mut sector = 19;
        let mut data = Vec::new();
        for (name, content) in files {
            folder.extend(record(format!("{name};1").as_bytes(), sector, content.len(), false));
            data.extend_from_slice(content);
            data.resize(data.len().next_multiple_of(SECTOR), 0);
            sector = 19 + data.len() / SECTOR;
        }
        let mut image = vec![0u8; 19 * SECTOR];
        let pvd = &mut image[16 * SECTOR..17 * SECTOR];
        pvd[0] = 1;
        pvd[1..6].copy_from_slice(b"CD001");
        pvd[40..40 + self.volume_name.len()].copy_from_slice(self.volume_name.as_bytes());
        pvd[156..156 + root.len()].copy_from_slice(&root);
        image[18 * SECTOR..18 * SECTOR + folder.len()].copy_from_slice(&folder);
        image.extend(data);
        image
    }
}
