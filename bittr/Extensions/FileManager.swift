//
//  FileManager+Extensions.swift
//  bittr
//
//  Created by Tom Melters on 18/07/2023.
//

import Foundation

extension FileManager {
    
    /// Deletes LDK filesystem logger output before node start so logs stay small.
    /// Matches `BitcoinManager.startLDK` (`logs/ruben.log`) and legacy `ldk_node_latest.log`.
    /// No-op when a path does not exist (avoids spurious errors on first launch).
    static func deleteLDKNodeLogLatestFile() throws {
        let documentsPath = NSSearchPathForDirectoriesInDomains(.documentDirectory, .userDomainMask, true)[0]
        let logsDir = URL(fileURLWithPath: documentsPath).appendingPathComponent("logs", isDirectory: true)
        for name in ["ruben.log", "ldk_node_latest.log"] {
            let path = logsDir.appendingPathComponent(name).path
            guard FileManager.default.fileExists(atPath: path) else { continue }
            try FileManager.default.removeItem(atPath: path)
        }
    }
}
